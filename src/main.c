#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

int main()
{
    // Inicializa o GLFW
    if (!glfwInit())
    {
        fprintf(stderr, "Falha ao inicializar GLFW \n");
        return -1;
    }

    // Configura a versão do OpenGL
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800, 600, "Solar System Simulator", NULL, NULL);

    if (!window)
    {
        fprintf(stderr, "Falha ao criar a janela GLFW \n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Inicializa o GLEW
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        fprintf(stderr, "Falha ao inicializar GLEW \n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Loop principal
    while (!glfwWindowShouldClose(window))
    {
        // Processa a entrada
        glClearColor(0.05f, 0.05f, 0.05f, 1.0f); // Cor de fundo (espaço)
        glClear(GL_COLOR_BUFFER_BIT);

        // Troca os buffers e processa eventos (teclado/mouse)
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
