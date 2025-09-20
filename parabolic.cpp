#include <cmath>
#include <numeric>
#include <stdexcept>

#include "Generate.hpp"
#include "Shader.hpp"
#include "Vec2.hpp"
#include "glad/glad/glad.h"
#include "GLFW/glfw3.h"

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

Vec2f* fragment(const Vec2f& start, const Vec2f& end, const int& segments) {
    Vec2f* temp{new Vec2f[segments]};
    Vec2f offset{(end.x - start.x) / segments, (end.y - start.y) / segments};
    for(int i{0}, j{1}; i < segments; i = j, ++j)
        temp[i] = {start.x + offset.x * j, start.y + offset.y * j};

    return temp;
}

int main() {
    constexpr unsigned SCREEN_WIDTH = 1280u;
    constexpr unsigned SCREEN_HEIGHT = 720u;
    constexpr Vec2i SCREEN_SIZE = {SCREEN_WIDTH, SCREEN_HEIGHT};
    constexpr Vec2i POS_ZERO = {0, 0};

    constexpr int TRIANGLE_VERTICES = 3;
    constexpr int LINE_SEGMENTS = 12;

    const Vec2f* triangle{Generate::circle(POS_ZERO, 200.f, TRIANGLE_VERTICES, SCREEN_SIZE)};
    const Vec2f* segments[TRIANGLE_VERTICES]{};

    for(int i{0}, j{1}; j < TRIANGLE_VERTICES; i = j, ++j)
        segments[i] = fragment(triangle[i], triangle[j], LINE_SEGMENTS);
    segments[TRIANGLE_VERTICES - 1] = fragment(triangle[TRIANGLE_VERTICES - 1], triangle[0], LINE_SEGMENTS);
    Vec2i* indices{new Vec2i[TRIANGLE_VERTICES * LINE_SEGMENTS]};
    bool stop{false};
    for(int i{0}, j{1}; !stop; i = j, ++j) {
        if(j == TRIANGLE_VERTICES) j = 0, stop = true;
        for(int k{0}; k < LINE_SEGMENTS; ++k)
            indices[LINE_SEGMENTS * i + k] = {LINE_SEGMENTS * i + k, LINE_SEGMENTS * j + k};
    }

    for(int i{0}; i < TRIANGLE_VERTICES; ++i)
        for(int j{0}; j < LINE_SEGMENTS; ++j)
            printf("%f %f\n", segments[i][j].x, segments[i][j].y);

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
        glBufferData(GL_ARRAY_BUFFER, TRIANGLE_VERTICES * sizeof(Vec2f), triangle, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2f), (void*)0);
        // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(0);
        // glEnableVertexAttribArray(1);

        glBindVertexArray(VBA2);
        glBindBuffer(GL_ARRAY_BUFFER, VBO2);
        glBufferData(GL_ARRAY_BUFFER, TRIANGLE_VERTICES * LINE_SEGMENTS * sizeof(Vec2f), segments, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2f), (void*)0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, TRIANGLE_VERTICES * LINE_SEGMENTS * sizeof(Vec2i), indices, GL_STATIC_DRAW);
        // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);

        while(!glfwWindowShouldClose(window)) {
            inputHandler(window);

            glClearColor(.0f, .5f, .0f, 1.f);
            glClear(GL_COLOR_BUFFER_BIT);

            shaderProgram.useProgram();
            float intensity = std::sinf(glfwGetTime()) / 2.f + .5f;
            shaderProgram.set("redIntensity", intensity);
            // glBindVertexArray(VBA);
            // glLineWidth(5);
            glPointSize(4);
            // glDrawArrays(GL_TRIANGLES, 0, 3);
            // glDrawArrays(GL_LINE_LOOP, 0, TRIANGLE_VERTICES);
            // glDrawElements(GL_LINE_LOOP, segments, GL_UNSIGNED_INT, 0);
            // glDrawElements(GL_TRIANGLES, indicesSize, GL_UNSIGNED_INT, 0);
            glBindVertexArray(VBA2);
            // glDrawElements(GL_LINES, TRIANGLE_VERTICES * LINE_SEGMENTS, GL_UNSIGNED_INT, 0);
            glDrawArrays(GL_POINTS, 0, TRIANGLE_VERTICES * LINE_SEGMENTS);
            // for(int i{0}; i < ringCount; ++i) glDrawArrays(GL_LINE_LOOP, segments * i, segments);
            glBindVertexArray(0);

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    } catch(const std::exception& e) {
        printf("ERROR: %s\n", e.what());
    }
    delete[] indices;
    for(int i{0}; i < TRIANGLE_VERTICES; ++i) delete[] segments[i];
    delete[] triangle;
    glfwTerminate();
    return 0;
}
