#include "Shader.hpp"

#include <stdexcept>
#include <string>

Shader::Shader(const GLenum& type, const char* const& source) : m_shader{glCreateShader(type)}, m_type{type} {
    int success;
    char infoLog[512];

    glShaderSource(m_shader, 1, &source, nullptr);
    glCompileShader(m_shader);
    glGetShaderiv(m_shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(m_shader, 512, nullptr, infoLog);
        throw std::runtime_error("Shader compilation failed: " + std::string(infoLog));
    }
}

Shader::~Shader() { glDeleteShader(m_shader); }
