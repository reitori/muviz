#include "OpenGL/ParticleSystem/Emitter.h"

namespace viz{
    void Emitter::constructBuffers(){
        //We want all default initilaized particles for the particle SSBOs on GPU. So we need to pass this in 
        //via constructing the default parameters for particles on CPU and then passing its data to GPU upon creation
        //of SSBOs
        std::vector<Particle> freeParticles(MAX_PARTICLES);
        std::vector<Particle> freePerUpdateParticles(MAX_PARTICLES_PER_UPDATE);
        auto writeFlags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;
        auto readFlags = GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;

        
        //Particle new SSBO is a static array of Particle data structures. This is the only SSBO
        //that the CPU writes into and whose size is the total number of particles that may be admitted
        //into the Particles SSBO within a single update() call.
        glGenBuffers(1, &newParticleSSBO);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, newParticleSSBO);
        glBufferStorage(GL_SHADER_STORAGE_BUFFER_BINDING, sizeof(Particle) * MAX_PARTICLES_PER_UPDATE, freePerUpdateParticles.data(), writeFlags);
        pNewBuffPointer = (Particle*)glMapBufferRange(GL_SHADER_STORAGE_BUFFER, 0, sizeof(Particle) * MAX_PARTICLES_PER_UPDATE, writeFlags);


        //Particles SSBO is a static array of Particle data structures. Alive and Dead SSBOs
        //interface with the particle SSBO to define which indices in the array are considered
        //alive vs. dead
        //The CPU does not read or write into the Particle SSSBO
        glGenBuffers(1, &particleSSBO);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, particleSSBO);
        glBufferStorage(GL_SHADER_STORAGE_BUFFER, sizeof(Particle) * MAX_PARTICLES, freePerUpdateParticles.data(), 0);

        std::vector<GLuint> initialDeadParticles(MAX_PARTICLES);
        for(GLuint i = 0; i < MAX_PARTICLES; i++){
            initialDeadParticles[i] = i; //Initially all particles are dead
        } 
        //CPU never interacts with the dead partcle list. Only GPU for on-GPU management of particles
        glGenBuffers(1, &deadSSBO);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, deadSSBO);
        glBufferStorage(GL_SHADER_STORAGE_BUFFER, sizeof(GLuint) * MAX_PARTICLES, initialDeadParticles.data(), 0);

        //We only ever reset the dead counters
        GLuint startIndex = 0;
        glGenBuffers(1, &deadIndex);
        glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, deadIndex);
        glBufferStorage(GL_ATOMIC_COUNTER_BUFFER, sizeof(GLuint), &startIndex, writeFlags);
        dAtomicPointer = (GLuint*)glMapBufferRange(GL_ATOMIC_COUNTER_BUFFER, 0, sizeof(GLuint), writeFlags);

        //CPU does not interact with this buffer but only forwards the data for eventual rendering of particles.
        //Note that the quantifiers read/write are used to signify how the alive SSBO is used on GPU.
        //This does not have any correlation to with how the buffers are used on CPU, as in the buffers
        //are NOT dedicated buffers for which the CPU only reads from the aliveRead and only writes to the
        //aliveWrite. 
 
        //Note that aliveRead and aliveWrite are only integral types and are IDs of the buffers that live on GPU.
        //On every call to update, the aliveRead and aliveWrite integral types are swapped for ping-pong buffering
        //For example, after the very first call to update(), aliveRead and aliveWrite are swapped so that the id 
        //that corresponds to the true aliveRead buffer on GPU is now stored within aliveWrite and aliveRead stores`rrt `
        //the aliveWrite buffer id.

        std::vector<GLuint> initialAliveParticles(MAX_PARTICLES);
        for(GLuint i = 0; i < MAX_PARTICLES; i++){
            initialAliveParticles[i] = -1; //All of the particles are initially dead
        }

        //We never read or write into the alive SSBO from CPU. This is all handled by compute shaders
        glGenBuffers(1, &aliveReadSSBO);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, aliveReadSSBO);
        glBufferStorage(GL_SHADER_STORAGE_BUFFER, sizeof(GLuint) * MAX_PARTICLES, initialAliveParticles.data(), 0);

        glGenBuffers(1, &aliveWriteSSBO);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, aliveWriteSSBO);
        glBufferStorage(GL_SHADER_STORAGE_BUFFER, sizeof(GLuint) * MAX_PARTICLES, initialAliveParticles.data(), 0);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

        //Only ever reset the alive index atomic counter
        glGenBuffers(1, &aliveIndex);
        glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, aliveIndex);
        glBufferStorage(GL_ATOMIC_COUNTER_BUFFER, sizeof(GLuint), &startIndex, writeFlags);
        aAtomicPointer = (GLuint*)glMapBufferRange(GL_ATOMIC_COUNTER_BUFFER, 0, sizeof(GLuint), writeFlags);
        glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, 0);
    }

    Emitter::Emitter(const std::shared_ptr<Shader>& compute_effect_shader, float point_size, uint32_t max_particles){
        compEffectShader = compute_effect_shader;
        type = compEffectShader->getName();
        pointSize = point_size;
        MAX_PARTICLES = max_particles;
        mesh = nullptr;

        constructBuffers();
    }

    Emitter::Emitter(const std::shared_ptr<Shader>& compute_effect_shader, const std::shared_ptr<Mesh>& mesh, uint32_t max_particles){
        compEffectShader = compute_effect_shader; 
        type = compEffectShader->getName();
        MAX_PARTICLES = max_particles;
        this->mesh = mesh;

        constructBuffers();
    }

    void Emitter::update(const std::vector<Particle>& new_particles, float delTime){
        if(cpuParticleUpdates){

        }
        compEffectShader->setFloat("uDelTime", delTime);
        glBindBuffer(GL_ATOMIC_COUNTER_BUFFER, deadIndex);
        GLuint* indexIntoDead = (GLuint*)glMapBufferRange(GL_ATOMIC_COUNTER_BUFFER, 0, sizeof(GLuint), GL_MAP_READ_BIT);

    }

    void Emitter::update(float delTime){
        update(particleCreationFunc(delTime), delTime);
    }

    Emitter::~Emitter(){
        glDeleteBuffers(1, &particleSSBO);
        glDeleteBuffers(1, &deadSSBO);
        glDeleteBuffers(1, &aliveReadSSBO);
        glDeleteBuffers(1, &aliveWriteSSBO); 
    }
}