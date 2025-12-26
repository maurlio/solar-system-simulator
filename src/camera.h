#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>
#include <stdbool.h>

/**
 * Estrutura para armazenar o estado da câmera.
 */
typedef struct
{
    float distance;
    float horizontal_angle;
    float vertical_angle;
    double last_cursor_x;
    double last_cursor_y;
    bool is_dragging;
} Camera;

/**
 * Inicializa a câmera com valores padrão.
 */
void camera_init(Camera *camera);

/**
 * Configura as matrizes de projeção e visualização da câmera.
 */
void camera_update_projection(int width, int height);

/**
 * Calcula e aplica a matriz de visualização (LookAt) baseada no estado da câmera.
 */
void camera_apply_view(Camera *camera);

/* Handles GLFW para controle da câmera */

/**
 * Gerencia o zoom via scroll do mouse.
 */
void camera_on_scroll(GLFWwindow *window, double xoffset, double yoffset);

/**
 * Gerencia a rotação da câmera via movimento do cursor.
 */
void camera_on_cursor_move(GLFWwindow *window, double xpos, double ypos);

/**
 * Gerencia o estado de clique do mouse (início/fim do arrasto).
 */
void camera_on_mouse_click(GLFWwindow *window, int button, int action, int mods);

#endif
