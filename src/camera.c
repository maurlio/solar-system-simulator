#include "camera.h"
#include <GL/glu.h>
#include <math.h>

/**
 * Fator de conversão Graus em Radianos (PI / 180)
 */
#define DEGREE_TO_RADIAN 0.01745329f

/**
 * Limites de zoom
 */
#define MIN_ZOOM_DISTANCE 2.0f
#define MAX_ZOOM_DISTANCE 200.0f

/**
 * Limite vertical para evitar Gimbal Lock visual (quase 90 graus)
 */
#define MAX_VERTICAL_ANGLE 89.0f

void camera_init(Camera *camera)
{
    camera->distance = 40.0f;
    camera->horizontal_angle = 0.0f;
    camera->vertical_angle = 45.0f;
    camera->last_cursor_x = 0.0;
    camera->last_cursor_y = 0.0;
    camera->is_dragging = 0;
}

void camera_update_projection(int width, int height)
{
    /* Evita divisão por zero */
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, (double)width / (double)height, 0.01, 1000.0);
}

void camera_apply_view(Camera *camera)
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /**
     * Conversão para coordenadas esféricas
     * x = r * cos(phi) * sin(theta)
     * y = r * sin(phi)
     * z = r * cos(phi) * cos(theta)
     */

    float theta = camera->horizontal_angle * DEGREE_TO_RADIAN;
    float phi = camera->vertical_angle * DEGREE_TO_RADIAN;

    float cam_x = camera->distance * cosf(phi) * sinf(theta);
    float cam_y = camera->distance * sinf(phi);
    float cam_z = camera->distance * cosf(phi) * cosf(theta);

    gluLookAt(cam_x, cam_y, cam_z, 
              0.0f, 0.0f, 0.0f,    
              0.0f, 1.0f, 0.0f);   
}

void camera_on_scroll(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)xoffset;

    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);
    if (!camera)
        return;

    camera->distance -= (float)yoffset * 2.0f; /* Zoom in/out */

    /* Limitação da distância */
    if (camera->distance < MIN_ZOOM_DISTANCE)
        camera->distance = MIN_ZOOM_DISTANCE;

    if (camera->distance > MAX_ZOOM_DISTANCE)
        camera->distance = MAX_ZOOM_DISTANCE;
}

void camera_on_cursor_move(GLFWwindow *window, double xpos, double ypos)
{
    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);
    if (!camera)
        return;

    if (camera->is_dragging)
    {
        float sensitivity = 0.5f;

        /* Calcula delta do movimento */
        double delta_x = xpos - camera->last_cursor_x;
        double delta_y = ypos - camera->last_cursor_y;

        camera->horizontal_angle += delta_x * sensitivity;
        camera->vertical_angle += delta_y * sensitivity;

        /* Limitar o ângulo vertical para evitar inversões */
        if (camera->vertical_angle > 89.0f)
            camera->vertical_angle = 89.0f;

        if (camera->vertical_angle < -89.0f)
            camera->vertical_angle = -89.0f;
    }

    /* Atualiza última posição conhecida para o próximo frame */
    camera->last_cursor_x = xpos;
    camera->last_cursor_y = ypos;
}

void camera_on_mouse_click(GLFWwindow *window, int button, int action, int mods)
{
    (void)mods; /* Modificadores (Shift/Ctrl) ignorados */

    Camera *camera = (Camera *)glfwGetWindowUserPointer(window);
    if (!camera)
        return;

    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        camera->is_dragging = (action == GLFW_PRESS);
    }
}
