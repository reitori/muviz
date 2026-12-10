#include "OpenGL/ParticleSystem/ParticleSystem.h"

namespace viz{
    ParticleSystem::ParticleSystem(){
        determineAvailability = ShaderManager::get("ParticlePartition");
        addFromDead = ShaderManager::get("ParticleAddFromDead");
        addFromAlive = ShaderManager::get("ParticleAddFromAlive");

        glCreateBuffers(1, &totalFromDead);
        glCreateBuffers(1, &totalFromAlive);

        GLuint defaultValues[3] = {0, 0, 0};
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER, totalFromDead);
        glBufferStorage(GL_DRAW_INDIRECT_BUFFER, sizeof(GLuint) * 3, &defaultValues, 0); //CParticlePartition

        glBindBuffer(GL_DRAW_INDIRECT_BUFFER, totalFromAlive);
        glBufferStorage(GL_DRAW_INDIRECT_BUFFER, sizeof(GLuint) * 3, &defaultValues, 0); //ParticlePartition 
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER, 0);

        
    }

    void ParticleSystem::addEmitter(const std::shared_ptr<Emitter>& emitter){
        auto index = type_index.find(emitter->type);
        if(index != type_index.end()){
            std::vector<std::shared_ptr<Emitter>> newEmitterType = {emitter};
            types_emitters.push_back(newEmitterType);
            type_index.insert({emitter->type, types_emitters.size() - 1});
        }else{
            types_emitters[index->second].push_back(emitter);
        }
    }

    void ParticleSystem::update(const float delTime){

    }
}