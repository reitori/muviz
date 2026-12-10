#ifndef PARTICLESYSTEM_H
#define PARTICLESYSTEM_H

#include <glm/glm.hpp>

#include <unordered_map>
#include <vector>

#include "OpenGL/ShaderManager.h"
#include "OpenGL/ParticleSystem/Emitter.h"

namespace viz{
    class ParticleSystem{
        public:
            ParticleSystem();
            void addEmitter(const std::shared_ptr<Emitter>& emitter);

            void update(const float delTime);
        private:
            std::vector<std::vector<std::shared_ptr<Emitter>>> types_emitters;
            std::unordered_map<std::string, size_t> type_index;

            //3-stage pre-effect compute process to determine availability of shaders
            std::shared_ptr<Shader> determineAvailability, addFromDead, addFromAlive;
            GLuint totalFromDead, totalFromAlive; //determineAvailability compute shader determines 
                                                  //how many indices may be taken from dead and from alive
                                                  //Most of the time totalFromDead will always be equal to the
                                                  //number of particles is requested for an emitter to add.
                                                  //It is only in the case of the requested number being greater
    };
}
#endif