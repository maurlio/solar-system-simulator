/**
 * @file camera.h
 * @brief Declarações relacionadas à câmera
 */
#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>

/**
 * @brief Estrutura para armazenar o estado da câmera
 */
typedef struct
{
    float distance;
    float horizontal_angle;
    float vertical_angle;
    double last_x;
    double last_y;
    int mouse_pressed;
} Camera;

/**
 * @brief Inicializa a câmera com valores padrão
 * @param camera Ponteiro para a estrutura Camera a ser inicializada
 */
void init_camera(Camera *camera);

/**
 * @brief Configura as matrizes de projeção e visualização da câmera
 * @param width Largura da janela
 * @param height Altura da janela
 */
void setup_camera_projection(int width, int height);

/**
 * @brief Aplica a visualização da câmera
 * @param camera Ponteiro para a estrutura Camera
 */
void apply_camera_view(Camera *camera);

/** Handles GLFW para controle da câmera */

/**
 * @brief Callback para o scroll do mouse
 * @param window Ponteiro para a janela GLFW
 * @param xoffset Deslocamento em x do scroll
 * @param yoffset Deslocamento em y do scroll
 */
void handle_camera_scroll(GLFWwindow *window, double xoffset, double yoffset);

/**
 * @brief Callback para a movimentação do cursor do mouse
 * @param window Ponteiro para a janela GLFW
 * @param xpos Posição x do cursor
 * @param ypos Posição y do cursor
 */
void handle_camera_cursor(GLFWwindow *window, double xpos, double ypos);

/**
 * @brief Callback para os botões do mouse
 * @param window Ponteiro para a janela GLFW
 * @param button Botão do mouse
 * @param action Ação do botão (pressionado ou liberado)
 * @param mods Modificadores de teclado
 */
void handle_camera_mouse_button(GLFWwindow *window, int button, int action, int mods);

#endif
