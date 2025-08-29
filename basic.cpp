#include "glad/glad/glad.h"
#include "GLFW/glfw3.h"
#include <cstdio>
#include <cmath>
#include <stdexcept>

#include "Generate.hpp"
#include "Shader.hpp"
#include "Vec2.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void init() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

void inputHandler(GLFWwindow* window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main() {
    int segments{24};
    Vec2f* circle{Generate::circle(-312.f, 0.f, 200.f, segments, 1024, 768)};
    // for(int i{0}; i < segments * 2; ++i) printf("%f\n", circle[i]);
    // Vec2f* circleSaw{Generate::circleSaw(0.f, 0.f, 200.f, 300.f, segments, 1024, 768)};
    // Vec2f* circleLinearGear{Generate::circleLinearGear(0.f, 0.f, 200.f, 300.f, segments, 1024, 768)};
    unsigned indices[] {
        0, 1, 2,
        2, 3, 4,
        4, 5, 6,
        6, 7, 8,
        8, 9, 10,
        10, 11, 12,
        12, 13, 14,
        14, 15, 16,
        16, 17, 18,
        18, 19, 20,
        20, 21, 22,
        22, 23, 0,
        0, 2, 4,
        4, 6, 8,
        8, 10, 12,
        12, 14, 16,
        16, 18, 20,
        20, 22, 0,
        0, 4, 8,
        8, 12, 16,
        16, 20, 0,
        0, 8, 16
    };
    // unsigned indices[] {
        // 0, 1, 2,
        // 3, 4, 5,
        // 6, 7, 8,
        // 9, 10, 11,
        // 12, 13, 14,
        // 15, 16, 17,
        // 18, 19, 20,
        // 21, 22, 23,
        // 24, 25, 26,
        // 27, 28, 29,
        // 30, 31, 32,
        // 33, 34, 35,
        // 36, 37, 38,
        // 39, 40, 41,
        // 42, 43, 44,
        // 45, 46, 47, 0
    // };

    const char* const& VERTEX_SRC{
        "#version 330 core\n"
        "layout (location = 0) in vec2 pos;"
        "void main() { gl_Position = vec4(pos, 0.0f, 1); }"
    };

    const char* const& FRAGMENT_SRC{
        "#version 330 core\n"
        "out vec4 outColor;"
        "void main() { outColor = vec4(.1f, .5f, .5f, 1.f); }"
    };

    try {
        init();
        GLFWwindow* window{glfwCreateWindow(1024, 768, "Hello World", nullptr, nullptr)};
        if(!window) throw std::runtime_error("Failed to create window");
        glfwMakeContextCurrent(window);
        if(!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) throw std::runtime_error("Failed to initialize GLAD");

        const Shader vertexShader{GL_VERTEX_SHADER, VERTEX_SRC};
        const Shader fragmentShader{GL_FRAGMENT_SHADER, FRAGMENT_SRC};
        const Program shaderProgram{vertexShader, fragmentShader};

        unsigned VBA;
        glGenVertexArrays(1, &VBA);

        unsigned VBO;
        glGenBuffers(1, &VBO);

        unsigned EBO;
        glGenBuffers(1, &EBO);

        glBindVertexArray(VBA);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, segments * sizeof(Vec2f), circle, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);

        while(!glfwWindowShouldClose(window)) {
            inputHandler(window);

            glClearColor(.8f, .5f, .0f, 1.f);
            glClear(GL_COLOR_BUFFER_BIT);

            shaderProgram.useProgram();
            glBindVertexArray(VBA);
            glLineWidth(5);
            // glPointSize(4);
            // glDrawArrays(GL_TRIANGLES, 0, 3);
            // glDrawArrays(GL_LINE_STRIP, 0, segments);
            // glDrawElements(GL_LINE_STRIP, 2 * segments + 1, GL_UNSIGNED_INT, 0);
            glDrawElements(GL_TRIANGLES, 66, GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    } catch(const std::exception& e) {
        printf("ERROR: %s\n", e.what());
    }
    glfwTerminate();
    delete[] circle;
    return 0;
}