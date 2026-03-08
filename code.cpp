#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

// vertex shader
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;

layout (location = 1) in vec3 aColor; // new color input Updated so colors works

out vec3 ourColor; // pass to fragment shader, also update so colors works

void main()
{
    gl_Position = vec4(aPos, 1.0);
    ourColor = aColor; // updated so colors works

}
)";

// fragment shader
const char* fragmentShaderSource = R"(
#version 330 core
in vec3 ourColor; // receive from vertex shader, Update so colors works
out vec4 FragColor;

void main()
{
    FragColor = vec4(ourColor, 1.0);
}
)";

int WinMain()
{
    // init glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1000, 900, "Triangle", NULL, NULL);
    glfwMakeContextCurrent(window);

    // load opengl
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    glViewport(0, 0, 1000, 900);

    float vertices[] = {
        // first triangle (orange, left)
        -0.9f, -0.5f, 0.0f,  1.0f, 0.5f, 0.2f,
         0.0f, -0.5f, 0.0f,  1.0f, 0.5f, 0.2f,
        -0.45f, 0.5f, 0.0f,  1.0f, 0.5f, 0.2f,

        // second triangle (cyan, right)
         0.0f, -0.5f, 0.0f,  0.0f, 1.0f, 1.0f,
         0.9f, -0.5f, 0.0f,  0.0f, 1.0f, 1.0f,
         0.45f, 0.5f, 0.0f,  0.0f, 1.0f, 1.0f
    };

    // VAO + VBO
    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute (3 floats)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color attribute (3 floats), Upadted so colors works
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    // compile vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // compile fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // shader program
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        //Update to make two triangles
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}
