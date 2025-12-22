#include <GL/glew.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <stdio.h>
#include "celestial.h"
#include "physics.h"

#define NUM_BODIES 4 // Sol, Terra, Mercurio, Vênus

// Variaveis de controle da câmera
float camera_distance = 20.0f;
float camera_horizontal_angle = 0.0f;
float camera_vertical_angle = 0.0f;
double last_x, last_y;
int mouse_pressed = 0;

// Função de callback para movimentação do mouse
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    camera_distance -= (float)yoffset * 2.0f;

    if (camera_distance < 2.0f)
        camera_distance = 2.0f;
    if (camera_distance > 100.0f)
        camera_distance = 100.0f;
}

// Função de callback para posição do cursor
void cursor_position_callback(GLFWwindow *window, double xpos, double ypos)
{
    if (mouse_pressed)
    {
        float sensitivity = 0.5f;
        camera_horizontal_angle += (xpos - last_x) * sensitivity;
        camera_vertical_angle += (ypos - last_y) * sensitivity;

        // Limitar o ângulo vertical para evitar inversões
        if (camera_vertical_angle > 89.0f)
            camera_vertical_angle = 89.0f;
        if (camera_vertical_angle < -89.0f)
            camera_vertical_angle = -89.0f;
    }

    last_x = xpos;
    last_y = ypos;
}

// Função de callback para botões do mouse
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        mouse_pressed = (action == GLFW_PRESS);
    }
}

// Função para configurar as matrizes de projeção e visualização
void setup_matrices(int width, int height)
{
    if (height == 0)
        height = 1;

    // Configuração basica do pipeline fixo (teste)
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)width / (float)height;
    gluPerspective(45.0f, aspect, 0.1f, 200.0f);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Calcula a posição da câmera com base nos ângulos e distância
    float cam_x = camera_distance * cosf(camera_vertical_angle * 0.0174f) * sinf(camera_horizontal_angle * 0.0174f);
    float cam_y = camera_distance * sinf(camera_vertical_angle * 0.0174f);
    float cam_z = camera_distance * cosf(camera_vertical_angle * 0.0174f) * cosf(camera_horizontal_angle * 0.0174f);

    gluLookAt(cam_x, cam_y, cam_z, // Posição da câmera
              0.0f, 0.0f, 0.0f,    // Ponto para onde a câmera está olhando
              0.0f, 1.0f, 0.0f);   // Vetor "up" da câmera
}

// Desenha um corpo celeste
void draw_celestial_body(Celestial *body)
{
    glPushMatrix();

    glTranslatef(body->position[0], body->position[1], body->position[2]);
    glColor3f(body->color[0], body->color[1], body->color[2]);

    GLUquadric *quad = gluNewQuadric();
    gluSphere(quad, body->radius, 32, 32);
    gluDeleteQuadric(quad);

    glPopMatrix();
}

// Função principal
int main()
{
    // Inicializa o GLFW
    if (!glfwInit())
    {
        fprintf(stderr, "Falha ao inicializar GLFW \n");
        return -1;
    }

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

    // Configura callbacks
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glEnable(GL_DEPTH_TEST);

    Celestial bodies[NUM_BODIES] = {
        {.name = "Sol", .mass = 1000.0f, .position = {0, 0, 0}, .radius = 3.0f, .color = {1, 0.9, 0}},
        {.name = "Mercurio", .mass = 0.5f, .position = {10, 0, 0}, .velocity = {0, 0, 3.16f}, .radius = 0.4f, .color = {0.7, 0.7, 0.7}},
        {.name = "Venus", .mass = 0.9f, .position = {18, 0, 0}, .velocity = {0, 0, 2.35f}, .radius = 0.7f, .color = {0.9, 0.6, 0.2}},
        {.name = "Terra", .mass = 1.0f, .position = {30, 0, 0}, .velocity = {0, 0, 1.82f}, .radius = 0.8f, .color = {0.2, 0.5, 1.0}}};

    // Loop principal
    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        setup_matrices(width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Atualiza física várias vezes por frame para estabilidade
        for (int step = 0; step < 50; step++)
        {
            for (int i = 1; i < NUM_BODIES; i++)
            {
                apply_gravity(&bodies[0], &bodies[i]);
                update_position(&bodies[i]);
            }
        }

        // Atualiza física e desenha corpos celestes
        for (int i = 0; i < NUM_BODIES; i++)
        {
            draw_celestial_body(&bodies[i]);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
