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
};


#endif //GLFIRST_PROGRAM_HPP