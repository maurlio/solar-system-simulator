#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "camera.h"
#include "celestial.h"
#include "renderer.h"
#include "physics.h"
#include "stars.h"

/**
 * Configurações da Janela.
 */
#define WIDTH 800
#define HEIGHT 600
#define TITLE "Solar System Simulator"

/**
 * Configurações da Simulação.
 */
#define NUM_BODIES 9
#define TRAIL_UPDATE_FREQ 10 /* Atualiza trilha a cada X ticks de física */
#define INFO_UPDATE_FREQ 60  /* Atualiza console a cada X frames de render */
#define MAX_FRAME_TIME 0.25  /* Limite para evitar "espiral da morte" na física */

static const Celestial kInitialBodies[NUM_BODIES] = {
    {.name = "Sol", .mass = 1000.0f, .position = {0, 0, 0}, .radius = 4.0f, .color = {1.0, 0.9, 0.0}, .has_rings = false},
    {.name = "Mercurio", .mass = 0.5f, .position = {12, 0, 0}, .velocity = {0, 0, 3.50f}, .radius = 0.4f, .color = {0.7, 0.7, 0.7}},
    {.name = "Venus", .mass = 0.9f, .position = {22, 0, 0}, .velocity = {0, 0, 2.60f}, .radius = 0.7f, .color = {0.9, 0.6, 0.2}},
    {.name = "Terra", .mass = 1.0f, .position = {35, 0, 0}, .velocity = {0, 0, 2.10f}, .radius = 0.8f, .color = {0.2, 0.5, 1.0}},
    {.name = "Marte", .mass = 0.7f, .position = {50, 0, 0}, .velocity = {0, 0, 1.70f}, .radius = 0.6f, .color = {1.0, 0.3, 0.1}},
    {.name = "Jupiter", .mass = 15.0f, .position = {80, 0, 0}, .velocity = {0, 0, 1.30f}, .radius = 2.5f, .color = {0.8, 0.7, 0.5}},
    {.name = "Saturno", .mass = 12.0f, .position = {115, 0, 0}, .velocity = {0, 0, 1.10f}, .radius = 2.2f, .color = {0.85, 0.75, 0.5}, .has_rings = true},
    {.name = "Urano", .mass = 8.0f, .position = {150, 0, 0}, .velocity = {0, 0, 0.90f}, .radius = 1.5f, .color = {0.5, 0.8, 0.9}},
    {.name = "Netuno", .mass = 9.0f, .position = {180, 0, 0}, .velocity = {0, 0, 0.80f}, .radius = 1.4f, .color = {0.2, 0.3, 0.9}}};

/**
 * Exibe status da simulação no terminal.
 */
void console_log_telemetry(Celestial *bodies, float camera_distance)
{
    printf("\033[H\033[J");
    printf("Solar System Simulator - Status \n");
    printf("Controles: Scroll (Zoom) | Mouse (Orbitar)\n");
    printf("Distância da câmera: %.2f \n\n", camera_distance);

    printf("%-10s | %-10s | %-14s | %-10s\n", "Corpo", "Dist(Sol)", "Pos(X, Z)", "Velocidade");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < NUM_BODIES; i++)
    {
        float distance = glm_vec3_norm(bodies[i].position);
        float velocity = glm_vec3_norm(bodies[i].velocity);

        printf("%-10s | %10.2f | (%5.1f, %5.1f) | %10.2f\n",
               bodies[i].name,
               distance,
               bodies[i].position[0], bodies[i].position[2],
               velocity);
    }
}

/**
 * * Atualiza a física de todos os corpos.
 */
void update_simulation(Celestial *bodies, int *physics_ticks)
{
    for (int i = 1; i < NUM_BODIES; i++)
    {
        physics_apply_gravity(&bodies[0], &bodies[i], PHYSICS_TIMESTEP);
        physics_integrate(&bodies[i], PHYSICS_TIMESTEP);

        /* Gerenciamento do rastro (Trail) */
        if (*physics_ticks % TRAIL_UPDATE_FREQ == 0)
        {
            glm_vec3_copy(bodies[i].position, bodies[i].trail[bodies[i].trail_head_index]);
            bodies[i].trail_head_index = (bodies[i].trail_head_index + 1) % MAX_TRAIL_POINTS;

            if (bodies[i].trail_length < MAX_TRAIL_POINTS)
                bodies[i].trail_length++;
        }
    }

    (*physics_ticks)++;
}

/**
 * Inicializa o array de corpos celestes com os dados estáticos e prepara buffers.
 */
void setup_simulation_bodies(Celestial *bodies)
{
    memcpy(bodies, kInitialBodies, sizeof(kInitialBodies));

    for (int i = 0; i < NUM_BODIES; i++)
    {
        bodies[i].trail_head_index = 0;
        bodies[i].trail_length = 0;
        memset(bodies[i].trail, 0, sizeof(bodies[i].trail)); 
    }
}

int main()
{
    /* Inicializa o GLFW */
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

    /* Inicializa o GLEW */
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        fprintf(stderr, "Falha ao inicializar GLEW \n");
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    Camera camera;
    camera_init(&camera);
    glfwSetWindowUserPointer(window, &camera);

    /* Configura callbacks */
    glfwSetScrollCallback(window, camera_on_scroll);
    glfwSetCursorPosCallback(window, camera_on_cursor_move);
    glfwSetMouseButtonCallback(window, camera_on_mouse_click);

    glEnable(GL_DEPTH_TEST);

    /* Inicialização de Subsistemas */
    renderer_init();
    stars_init();

    /* Configuração dos corpos celestes */
    Celestial bodies[NUM_BODIES];
    memcpy(bodies, kInitialBodies, sizeof(bodies));

    double last_time = glfwGetTime();
    double accumulator = 0.0;

    int frame_count = 0;
    int physics_ticks = 0;

    while (!glfwWindowShouldClose(window))
    {
        double current_time = glfwGetTime();
        double frame_time = current_time - last_time;
        last_time = current_time;

        /* Previne o frame de demorar muito (ex: debug break) */
        if (frame_time > MAX_FRAME_TIME)
            frame_time = MAX_FRAME_TIME;

        accumulator += frame_time;

        glfwPollEvents();

        /* Atualização de Física (Passo de tempo fixo) */
        while (accumulator >= PHYSICS_TIMESTEP)
        {
            update_simulation(bodies, &physics_ticks);
            accumulator -= PHYSICS_TIMESTEP;
        }

        /* Renderização */
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        camera_update_projection(width, height);
        camera_apply_view(&camera);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        stars_draw();

        /* Desenha corpos celestes */
        for (int i = 0; i < NUM_BODIES; i++)
        {
            if (i > 0)
            {
                renderer_draw_trail(&bodies[i]);
            }

            renderer_draw_celestial(&bodies[i]);
        }

        /* Atualização de Debug/Status */
        frame_count++;
        if (frame_count % INFO_UPDATE_FREQ == 0)
        {
            console_log_telemetry(bodies, camera.distance);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer_terminate();
    glfwTerminate();

    return 0;
}
