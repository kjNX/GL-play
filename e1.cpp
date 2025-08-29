#include "glad/glad/glad.h"
#include "GLFW/glfw3.h"
#include <cstdio>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void inputHandler(GLFWwindow* window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

float* generateCircle(const float& posX, const float& posY, const float& radius, const int& segments) {
    const int& fullSize{segments * 2};
    float* temp{new float[fullSize]}; // x and y
    int i{0};
    for(float angle{0.f}; angle < 2 * M_PI && i < fullSize; ++i, angle += 2 * M_PI / segments) {
        temp[i] = posX + radius * sin(angle);
        temp[++i] = posY + radius * cos(angle);
    }
    return temp;
}

int main() {
    int success;
    char infoLog[512];

    float vertices1[] = {
        -.5f, .5f,
        -.75f, -.5f,
        -.25f, -.5f
    };

    float vertices2[] = {
        .5f, .5f,
        .75f, -.5f,
        .25f, -.5f
    };

    const char* const& vertexShaderSrc = "#version 330 core\n"
    "layout (location = 0) in vec2 pos;"
    "void main(){"
        "gl_Position = vec4(pos, 0.f, 1);"
    "}\0";

    const char* const& fragmentShader1Src = "#version 330 core\n"
    "out vec4 outColor;"
    "void main(){"
        "outColor = vec4(1.f, .5f, .2f, 1.f);"
    "}\0";

    const char* const& fragmentShader2Src = "#version 330 core\n"
    "out vec4 outColor;"
    "void main(){"
        "outColor = vec4(.9f, .8f, .0f, 1.f);"
    "}\0";

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window{glfwCreateWindow(1024, 768, "Hello World", nullptr, nullptr)};
    if(!window) {
        printf("Failed to create window");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        printf("Failed to initialize GLAD");
        return -1;
    }

    unsigned int vertexShader{glCreateShader(GL_VERTEX_SHADER)};
    glShaderSource(vertexShader, 1, &vertexShaderSrc, nullptr);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        printf("Failed to compile vertex shader: %s\n", infoLog);
        return -1;
    }

    unsigned int fragmentShader1{glCreateShader(GL_FRAGMENT_SHADER)};
    glShaderSource(fragmentShader1, 1, &fragmentShader1Src, nullptr);
    glCompileShader(fragmentShader1);
    glGetShaderiv(fragmentShader1, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(fragmentShader1, 512, nullptr, infoLog);
        printf("Failed to compile fragment shader #1: %s\n", infoLog);
        return -1;
    }

    unsigned int fragmentShader2{glCreateShader(GL_FRAGMENT_SHADER)};
    glShaderSource(fragmentShader2, 1, &fragmentShader2Src, nullptr);
    glCompileShader(fragmentShader2);
    glGetShaderiv(fragmentShader2, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(fragmentShader2, 512, nullptr, infoLog);
        printf("Failed to compile fragment shader #2: %s\n", infoLog);
        return -1;
    }

    unsigned int shaderProgram1{glCreateProgram()};
    glAttachShader(shaderProgram1, vertexShader);
    glAttachShader(shaderProgram1, fragmentShader1);
    glLinkProgram(shaderProgram1);
    glGetProgramiv(shaderProgram1, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram1, 512, nullptr, infoLog);
        printf("Failed to link shader program #1: %s\n", infoLog);
        return -1;
    }

    unsigned int shaderProgram2{glCreateProgram()};
    glAttachShader(shaderProgram2, vertexShader);
    glAttachShader(shaderProgram2, fragmentShader2);
    glLinkProgram(shaderProgram2);
    glGetProgramiv(shaderProgram2, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram2, 512, nullptr, infoLog);
        printf("Failed to link shader program #2: %s\n", infoLog);
        return -1;
    }

    unsigned int VAO1;
    glGenVertexArrays(1, &VAO1);
    unsigned int VBO1;
    glGenBuffers(1, &VBO1);
    glBindVertexArray(VAO1);
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices1), vertices1, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    unsigned int VAO2;
    glGenVertexArrays(1, &VAO2);
    unsigned int VBO2;
    glGenBuffers(1, &VBO2);
    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    while(!glfwWindowShouldClose(window)) {
        inputHandler(window);

        glClearColor(.2f, .3f, .3f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram1);
        glBindVertexArray(VAO1);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glUseProgram(shaderProgram2);
        glBindVertexArray(VAO2);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}
