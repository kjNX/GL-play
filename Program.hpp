#ifndef GLFIRST_PROGRAM_HPP
#define GLFIRST_PROGRAM_HPP

#include "glad/glad/glad.h"

class Shader;

class Program {
private:
    GLuint m_program;

public:
    Program(const Shader& vertex, const Shader& fragment);
    ~Program();

    void useProgram() const;

    void set(const char* const& key, const int& value) const;
    void set(const char* const& key, const float& value) const;
    void set(const char* const& key, const bool& value) const;
    void set(const char* const& key, const unsigned& value) const;
    void set(const char* const& key, const double& value);
};


#endif //GLFIRST_PROGRAM_HPP