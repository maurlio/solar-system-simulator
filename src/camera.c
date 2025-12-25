/**
 * @file camera.c
 * @brief Implementações relacionadas à câmera
 */

#include "camera.h"
#include <GL/glu.h>
#include <math.h>

/**
 * @brief Inicializa a câmera com valores padrão
 * @param camera Ponteiro para a estrutura Camera a ser inicializada
 */
void init_camera(Camera *camera)
{
    camera->distance = 20.0f;
    camera->horizontal_angle = 0.0f;
    camera->vertical_angle = 0.0f;
    camera->last_x = 0.0;
    camera->last_y = 0.0;
    camera->mouse_pressed = 0;
}

/**
 * @brief Configura as matrizes de projeção da câmera
 * @param width Largura da janela
 * @param height Altura da janela
 */
void setup_camera_projection(int width, int height)
{
    // Evita divisão por zero
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, (double)width / (double)height, 0.01, 1000.0);
}

/**
 * @brief Aplica a visualização da câmera
 * @param camera Ponteiro para a estrutura Camera
 */
void apply_camera_view(Camera *camera)
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float cam_x = camera->distance * cosf(camera->vertical_angle * 0.0174f) * sinf(camera->horizontal_angle * 0.0174f);
    float cam_y = camera->distance * sinf(camera->vertical_angle * 0.0174f);
    float cam_z = camera->distance * cosf(camera->vertical_angle * 0.0174f) * cosf(camera->horizontal_angle * 0.0174f);

    gluLookAt(cam_x, cam_y, cam_z, // Posição da câmera
              0.0f, 0.0f, 0.0f,    // Ponto para onde a câmera está olhando
              0.0f, 1.0f, 0.0f);   // Vetor "up" da câmera
}

/**
 * @brief Callback para o scroll do mouse
 * @param window Ponteiro para a janela GLFW
 * @param xoffset Deslocamento em x do scroll
 * @param yoffset Deslocamento em y do scroll
 */
void handle_camera_scroll(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)window;
    (void)xoffset;

    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);

    if (!camera)
        return;

    camera->distance -= (float)yoffset * 2.0f;

    if (camera->distance < 2.0f)
        camera->distance = 2.0f;

    if (camera->distance > 200.0f)
        camera->distance = 200.0f;
}

/**
 * @brief Callback para o movimento do cursor do mouse
 * @param window Ponteiro para a janela GLFW
 * @param xpos Posição atual do cursor em x
 * @param ypos Posição atual do cursor em y
*/
void handle_camera_cursor(GLFWwindow *window, double xpos, double ypos)
{
    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);

    if (!camera)
        return;

    if (camera->mouse_pressed)
    {
        float sensitivity = 0.5f;
        camera->horizontal_angle += (xpos - camera->last_x) * sensitivity;
        camera->vertical_angle += (ypos - camera->last_y) * sensitivity;

        // Limitar o ângulo vertical para evitar inversões
        if (camera->vertical_angle > 89.0f)
            camera->vertical_angle = 89.0f;
        if (camera->vertical_angle < -89.0f)
            camera->vertical_angle = -89.0f;
    }

    camera->last_x = xpos;
    camera->last_y = ypos;
}

/**
 * @brief Callback para os botões do mouse
 * @param window Ponteiro para a janela GLFW
 * @param button Botão do mouse que foi pressionado ou liberado
 * @param action Ação (pressionado ou liberado)
 * @param mods Modificadores de teclado ativos
 */
void handle_camera_mouse_button(GLFWwindow *window, int button, int action, int mods)
{
    (void)mods;

    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);

    if (!camera)
        return;

    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        camera->mouse_pressed = (action == GLFW_PRESS);
    }
}
