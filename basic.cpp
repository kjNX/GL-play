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
    constexpr unsigned SCREEN_WIDTH = 1024u;
    constexpr unsigned SCREEN_HEIGHT = 768u;
    constexpr Vec2i SCREEN_SIZE = {SCREEN_WIDTH, SCREEN_HEIGHT};
    constexpr Vec2i POS_ZERO = {0,0};

    int segments{32};
    int ringCount{5};
    Vec2f* rings{Generate::multiRing(POS_ZERO, 200.f, segments, ringCount, SCREEN_SIZE)};
    // Vec2f* circle{Generate::circle(0.f, 0.f, 200.f, segments, 1024, 768)};
    // Vec2f* circleSaw{Generate::circleSaw(0.f, 0.f, 200.f, 300.f, segments, 1024, 768)};
    // Vec2f* circleLinearGear{Generate::circleLinearGear(0.f, 0.f, 200.f, 300.f, segments, 1024, 768)};
    Vec2f* snail{Generate::fermat(POS_ZERO, 80.f, segments, SCREEN_SIZE)};
    for(int i{0}; i < segments; ++i) printf("%f %f\n", snail[i].x, snail[i].y);
    // unsigned* indices{Generate::triangulate(segments)};
    int* indices{Generate::linear(segments)};
    // int indicesSize{3 * (segments - 2)};

    /*
    float triangle[]{
        0.f, .5f, 1.f, 0.f, 0.f,
        -.5f, -.5f, 0.f, 1.f, 0.f,
        .5f, -.5f, 0.f, 0.f, 1.f
    };
    */

    const char* const& VERTEX_SRC{
        "#version 330 core\n"
        "layout (location = 0) in vec2 pos;"
        // "layout (location = 1) in vec3 col;"
        // "out vec3 color;"
        "void main() {"
            "gl_Position = vec4(pos, 0.f, 1.f);"
            // "color = col;"
        "}"
    };

    const char* const& FRAGMENT_SRC{
        "#version 330 core\n"
        "uniform float redIntensity;"
        // "in vec3 color;"
        "out vec4 outColor;"
        "void main() { outColor = vec4(redIntensity, .5f, .5f, 1.f); }"
    };
    try {
        init();
        GLFWwindow* window{glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hello World", nullptr, nullptr)};
        if(!window) throw std::runtime_error("Failed to create window");
        glfwMakeContextCurrent(window);
        if(!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) throw std::runtime_error("Failed to initialize GLAD");

        const Shader vertexShader{GL_VERTEX_SHADER, VERTEX_SRC};
        const Shader fragmentShader{GL_FRAGMENT_SHADER, FRAGMENT_SRC};
        const Program shaderProgram{vertexShader, fragmentShader};

        unsigned VBA;
        glGenVertexArrays(1, &VBA);
        unsigned VBA2;
        glGenVertexArrays(1, &VBA2);

        unsigned VBO;
        glGenBuffers(1, &VBO);
        unsigned VBO2;
        glGenBuffers(1, &VBO2);

        unsigned EBO;
        glGenBuffers(1, &EBO);

        glBindVertexArray(VBA);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        // glBufferData(GL_ARRAY_BUFFER, segments * sizeof(Vec2f), circle, GL_STATIC_DRAW);
        glBufferData(GL_ARRAY_BUFFER, segments * sizeof(Vec2f), snail, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2f), (void*)0);
        // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, segments * sizeof(int), indices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        // glEnableVertexAttribArray(1);

        glBindVertexArray(VBA2);
        glBindBuffer(GL_ARRAY_BUFFER, VBO2);
        glBufferData(GL_ARRAY_BUFFER, ringCount * segments * sizeof(Vec2f), rings, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2f), (void*)0);
        // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);

        while(!glfwWindowShouldClose(window)) {
            inputHandler(window);

            glClearColor(.0f, .5f, .0f, 1.f);
            glClear(GL_COLOR_BUFFER_BIT);

            shaderProgram.useProgram();
            float intensity = sinf(glfwGetTime()) / 2.f + .5f;
            shaderProgram.set("redIntensity", intensity);
            glBindVertexArray(VBA);
            glLineWidth(5);
            // glPointSize(4);
            // glDrawArrays(GL_TRIANGLES, 0, 3);
            glDrawArrays(GL_LINE_STRIP, 0, segments);
            // glDrawElements(GL_LINE_LOOP, segments, GL_UNSIGNED_INT, 0);
            // glDrawElements(GL_TRIANGLES, indicesSize, GL_UNSIGNED_INT, 0);
            glBindVertexArray(VBA2);
            for(int i{0}; i < ringCount; ++i) glDrawArrays(GL_LINE_LOOP, segments * i, segments);
            glBindVertexArray(0);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    } catch(const std::exception& e) {
        printf("ERROR: %s\n", e.what());
    }
    delete[] indices;
    delete[] snail;
    glfwTerminate();
    return 0;
}
