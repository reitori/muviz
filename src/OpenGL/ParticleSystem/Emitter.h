#ifndef EMITTER_H
#define EMITTER_H

#include <functional>

#include "OpenGL/Shader.h"
#include "OpenGL/Scene/Mesh.h"

namespace viz{


    //std430 layout rules:
    //Structure alignment is the same as the alignment for the biggest structure member, 
    //where three-component vectors are not rounded up to the size of four-component vectors. 
    //Each structure will start on this alignment, and its size will be the space needed by its members,
    //according to the previous rules, rounded up to a multiple of the structure alignment.
    //Therefore, opt to use floats instead of vecs for optimal packing of data
    struct Particle{
        float px, py, pz; //position
        float ax, ay, az; //angles
        float vx, vy, vx; //velocity
        float avx, avy, avz; //angular velocity
        float cx, cy, cz, ca; //color
        float lifetime;
    };

    //Emitter requires a compute shader to manage particles and create effects.
    //Any shader used for Emitter is mandated to have a uniform uDelTime used to decrement the lifetime of particles.
    //Emitters only interact with storage block bindings 0 through 3 with the following bindings:
    //Binding 0: particleSSBO
    //Binding 1: deadSSBO
    //Binding 2: aliveReadSSBO
    //Binding 3: aliveWriteSSBO
    //Emitter types are based off the names of the compute effect shader that is provided
    class Emitter{
        public:
            Emitter() = delete;
            Emitter(const std::shared_ptr<Shader>& compute_effect_shader, float point_size, uint32_t max_particles = 1000000);
            Emitter(const std::shared_ptr<Shader>& compute_effect_shader, const std::shared_ptr<Mesh>& mesh, uint32_t max_particles = 1000000);

            void update(const std::vector<Particle>& new_particles, float delTime);
            void update(float delTime);

            void restart();

            void render();
 
            std::function<std::vector<Particle>(float delTime)> particleCreationFunc;
            bool cpuParticleUpdates = true;

            ~Emitter();
        private:
            friend ParticleSystem;
            void constructBuffers();

            uint32_t MAX_PARTICLES = 1000000, MAX_PARTICLES_PER_UPDATE = 1000;
            GLuint newParticleSSBO, particleSSBO, deadSSBO,  aliveReadSSBO, aliveWriteSSBO;
            Particle *pNewBuffPointer, *pBuffPointer;
            GLuint deadIndex, aliveIndex;
            GLuint *dAtomicPointer, *aAtomicPointer;

            std::shared_ptr<Mesh> mesh;
            std::shared_ptr<Shader> compEffectShader;
            float pointSize = 1.0f;
            std::string type;
    };
}

#endif