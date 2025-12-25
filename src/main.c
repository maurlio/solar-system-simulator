/**
 * Solar System Simulator
 */

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Headers do projeto
#include "camera.h"
#include "celestial.h"
#include "renderer.h"
#include "physics.h"
#include "stars.h"

#define WIDTH 800
#define HEIGHT 600
#define TITLE "Solar System Simulator"
#define NUM_BODIES 7 // Sol, Terra, Mercurio, Vênus, Marte, Júpiter e Saturno

// Constantes de Simulação
#define TRAIL_UPDATE_FREQ 10 // Atualiza trilha a cada X ticks de física
#define INFO_UPDATE_FREQ 60  // Atualiza console a cada X frames de render

static const Celestial kInitialBodies[NUM_BODIES] = {
    {.name = "Sol", .mass = 1000.0f, .position = {0, 0, 0}, .radius = 3.0f, .color = {1, 0.9, 0}, .has_rings = false},
    {.name = "Mercurio", .mass = 0.5f, .position = {12, 0, 0}, .velocity = {0, 0, 2.88f}, .radius = 0.4f, .color = {0.7, 0.7, 0.7}},
    {.name = "Venus", .mass = 0.9f, .position = {22, 0, 0}, .velocity = {0, 0, 2.13f}, .radius = 0.7f, .color = {0.9, 0.6, 0.2}},
    {.name = "Terra", .mass = 1.0f, .position = {35, 0, 0}, .velocity = {0, 0, 1.69f}, .radius = 0.8f, .color = {0.2, 0.5, 1.0}},
    {.name = "Marte", .mass = 0.7f, .position = {50, 0, 0}, .velocity = {0, 0, 1.41f}, .radius = 0.6f, .color = {1.0, 0.3, 0.1}},
    {.name = "Jupiter", .mass = 10.0f, .position = {80, 0, 0}, .velocity = {0, 0, 1.12f}, .radius = 2.0f, .color = {0.8, 0.7, 0.5}},
    {.name = "Saturno", .mass = 8.0f, .position = {110, 0, 0}, .velocity = {0, 0, 0.95f}, .radius = 1.7f, .color = {0.85, 0.75, 0.5}, .has_rings = true}};

void print_status(Celestial *bodies, float camera_distance)
{
    printf("\033[H\033[J");
    printf("Solar System Simulator - Status \n");
    printf("Distância da câmera: %.2f | Zoom: Scroll \n", camera_distance);

    for (int i = 0; i < NUM_BODIES; i++)
    {
        float distance = glm_vec3_norm(bodies[i].position);
        printf("%-10s | Dist: %6.2f | Pos: (%5.1f, %5.1f) | Vel: %5.2f\n",
               bodies[i].name, distance,
               bodies[i].position[0], bodies[i].position[2],
               glm_vec3_norm(bodies[i].velocity));
    }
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

    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, TITLE, NULL, NULL);

    if (!window)
    {
        fprintf(stderr, "Falha ao criar a janela GLFW \n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // Inicializa o GLEW
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        fprintf(stderr, "Falha ao inicializar GLEW \n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    Camera camera;
    init_camera(&camera);
    glfwSetWindowUserPointer(window, &camera);

    // Configura callbacks
    glfwSetScrollCallback(window, handle_camera_scroll);
    glfwSetCursorPosCallback(window, handle_camera_cursor);
    glfwSetMouseButtonCallback(window, handle_camera_mouse_button);

    glEnable(GL_DEPTH_TEST);

    render_init();
    init_stars();

    Celestial bodies[NUM_BODIES];
    memcpy(bodies, kInitialBodies, sizeof(bodies));

    for (int i = 0; i < NUM_BODIES; i++)
    {
        bodies[i].trail_index = 0;
        bodies[i].trail_count = 0;
    }

    double last_time = glfwGetTime();
    double accumulator = 0.0;
    int frame_count = 0;
    int physics_ticks = 0;

    // Loop principal
    while (!glfwWindowShouldClose(window))
    {
        double current_time = glfwGetTime();
        double frame_time = current_time - last_time;
        last_time = current_time;

        // Previne o frame de demorar muito (ex: debug break)
        if (frame_time > 0.25)
            frame_time = 0.25;

        accumulator += frame_time;

        // Frequência Fixa de fisica
        while (accumulator >= PHYSICS_TIMESTEP)
        {
            for (int i = 1; i < NUM_BODIES; i++)
            {
                apply_gravity(&bodies[0], &bodies[i], PHYSICS_TIMESTEP);
                update_position(&bodies[i], PHYSICS_TIMESTEP);

                if (physics_ticks % TRAIL_UPDATE_FREQ == 0)
                {
                    glm_vec3_copy(bodies[i].position, bodies[i].trail[bodies[i].trail_index]);
                    bodies[i].trail_index = (bodies[i].trail_index + 1) % MAX_TRAIL_POINTS;

                    if (bodies[i].trail_count < MAX_TRAIL_POINTS)
                        bodies[i].trail_count++;
                }
            }

            accumulator -= PHYSICS_TIMESTEP;
            physics_ticks++;
        }

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        setup_camera_projection(width, height);
        apply_camera_view(&camera);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        draw_stars();

        // Desenha corpos celestes
        for (int i = 0; i < NUM_BODIES; i++)
        {
            if (i > 0)
            {
                render_trail(&bodies[i]);
            }

            render_celestial(&bodies[i]);
        }

        frame_count++; 
        
        if (frame_count % INFO_UPDATE_FREQ == 0) 
        {
            print_status(bodies, camera.distance);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    render_cleanup();
    glfwTerminate();
    return 0;
}
