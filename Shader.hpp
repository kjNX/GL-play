#ifndef GLFIRST_SHADER_HPP
#define GLFIRST_SHADER_HPP

#include "Program.hpp"
#include "glad/glad/glad.h"

class Shader {
private:
    GLuint m_shader;
    GLenum m_type;

public:
    Shader(const GLenum& type, const char* const& source);
    ~Shader();

    friend Program::Program(const Shader&, const Shader&);
};


#endif //GLFIRST_SHADER_HPP