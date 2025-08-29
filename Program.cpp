#include "Program.hpp"

#include <stdexcept>

#include "Shader.hpp"

Program::Program(const Shader& vertex, const Shader& fragment) : m_program{glCreateProgram()} {
    int success;
    if(vertex.m_type == GL_VERTEX_SHADER && fragment.m_type == GL_FRAGMENT_SHADER) {
        glAttachShader(m_program, vertex.m_shader);
        glAttachShader(m_program, fragment.m_shader);
        glLinkProgram(m_program);
        glGetProgramiv(m_program, GL_LINK_STATUS, &success);
        if(!success) {
            char infoLog[512];
            glGetProgramInfoLog(m_program, 512, nullptr, infoLog);
            throw std::runtime_error("Program linking failed: " + std::string(infoLog));
        }
    } else throw std::runtime_error("Shaders incorrectos");
}

Program::~Program() { glDeleteProgram(m_program); }

void Program::useProgram() const { glUseProgram(m_program); }
