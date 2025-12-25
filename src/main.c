/**
 * Solar System Simulator
 */

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cglm/cglm.h>

#include "camera.h"
#include "celestial.h"
#include "physics.h"
#include "stars.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define NUM_BODIES 7 // Sol, Terra, Mercurio, Vênus, Marte, Júpiter e Saturno

void draw_celestial(Celestial *body);
void draw_trail(Celestial *body);
void draw_rings(float inner_radius, float outer_radius, float r, float g, float b);

// Desenha um corpo celeste
void draw_celestial(Celestial *body)
{
    glPushMatrix();
    glTranslatef(body->position[0], body->position[1], body->position[2]);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Define a cor do corpo celeste
    glColor3fv(body->color);

    // Emite luz própria no corpo celeste se for o Sol
    if (body->mass > 500.0f)
    {
        float emit[] = {body->color[0], body->color[1], body->color[2], 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    }
    else
    {
        float no_emit[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);
    }

    GLUquadric *quad = gluNewQuadric();
    gluSphere(quad, body->radius, 32, 32);

    // Desenha anéis se o corpo celeste tiver anéis
    if (body->has_rings)
    {
        glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
        draw_rings(body->radius * 1.5f, body->radius * 2.5f, 0.7f, 0.6f, 0.5f);
    }

    gluDeleteQuadric(quad);

    glDisable(GL_COLOR_MATERIAL);
    glPopMatrix();
}

// Desenha a trilha de um corpo celeste
void draw_trail(Celestial *body)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glLineWidth(1.0f);

    glBegin(GL_LINE_STRIP);

    for (int i = 0; i < body->trail_count; i++)
    {
        // Calcula o índice correto na trilha circular
        int index = (body->trail_index - i - 1 + MAX_TRAIL_POINTS) % MAX_TRAIL_POINTS;

        float alpha = 1.0f - ((float)i / body->trail_count);
        glColor4f(0.3f, 0.3f, 0.3f, alpha);

        glVertex3fv(body->trail[index]);
    }

    glEnd();
    glDisable(GL_BLEND);
}

// Desenha anéis ao redor de um corpo celeste
void draw_rings(float inner_radius, float outer_radius, float r, float g, float b)
{
    glPushMatrix();
    glRotatef(70, 1, 0, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(r, g, b, 0.6f);

    GLUquadric *quad = gluNewQuadric();
    gluDisk(quad, inner_radius, outer_radius, 64, 1);
    gluDeleteQuadric(quad);

    glDisable(GL_BLEND);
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

    Camera camera;
    init_camera(&camera);
    glfwSetWindowUserPointer(window, &camera);

    // Configura callbacks
    glfwSetScrollCallback(window, handle_camera_scroll);
    glfwSetCursorPosCallback(window, handle_camera_cursor);
    glfwSetMouseButtonCallback(window, handle_camera_mouse_button);

    glEnable(GL_DEPTH_TEST);

    Celestial bodies[NUM_BODIES] = {
        {.name = "Sol", .mass = 1000.0f, .position = {0, 0, 0}, .radius = 3.0f, .color = {1, 0.9, 0}, .has_rings = 0},
        {.name = "Mercurio", .mass = 0.5f, .position = {12, 0, 0}, .velocity = {0, 0, 2.88f}, .radius = 0.4f, .color = {0.7, 0.7, 0.7}},
        {.name = "Venus", .mass = 0.9f, .position = {22, 0, 0}, .velocity = {0, 0, 2.13f}, .radius = 0.7f, .color = {0.9, 0.6, 0.2}},
        {.name = "Terra", .mass = 1.0f, .position = {35, 0, 0}, .velocity = {0, 0, 1.69f}, .radius = 0.8f, .color = {0.2, 0.5, 1.0}},
        {.name = "Marte", .mass = 0.7f, .position = {50, 0, 0}, .velocity = {0, 0, 1.41f}, .radius = 0.6f, .color = {1.0, 0.3, 0.1}},
        {.name = "Jupiter", .mass = 10.0f, .position = {80, 0, 0}, .velocity = {0, 0, 1.12f}, .radius = 2.0f, .color = {0.8, 0.7, 0.5}},
        {.name = "Saturno", .mass = 8.0f, .position = {110, 0, 0}, .velocity = {0, 0, 0.95f}, .radius = 1.7f, .color = {0.85, 0.75, 0.5}, .has_rings = 1}};

    for (int i = 0; i < NUM_BODIES; i++)
    {
        bodies[i].trail_index = 0;
        bodies[i].trail_count = 0;
    }

    static int frame_count = 0;

    init_stars();

    // Loop principal
    while (!glfwWindowShouldClose(window))
    {
        frame_count++; // Incrementa o contador de frames

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        setup_camera_projection(width, height);
        apply_camera_view(&camera);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        draw_stars();

        // Atualiza física várias vezes por frame para estabilidade
        for (int step = 0; step < 40; step++)
        {
            for (int i = 1; i < NUM_BODIES; i++)
            {
                apply_gravity(&bodies[0], &bodies[i]);
                update_position(&bodies[i]);
            }
        }

        // Atualiza trilhas a cada 10 frames
        if (frame_count % 10 == 0)
        {
            for (int i = 1; i < NUM_BODIES; i++)
            {
                glm_vec3_copy(bodies[i].position, bodies[i].trail[bodies[i].trail_index]);
                bodies[i].trail_index = (bodies[i].trail_index + 1) % MAX_TRAIL_POINTS;

                if (bodies[i].trail_count < MAX_TRAIL_POINTS)
                    bodies[i].trail_count++;
            }
        }

        // Exibe informações no console a cada 60 frames
        if (frame_count % 60 == 0)
        {
            printf("\033[H\033[J");
            printf("Solar System Simulator - Status \n");
            printf("Distância da câmera: %.2f | Zoom: Scroll \n", camera.distance);

            for (int i = 0; i < NUM_BODIES; i++)
            {
                float dist = glm_vec3_norm(bodies[i].position);
                printf("%s - Distância do Sol: %.2f | Posição: (%.2f, %.2f, %.2f) | Velocidade: (%.2f, %.2f, %.2f) \n",
                       bodies[i].name, dist,
                       bodies[i].position[0], bodies[i].position[1], bodies[i].position[2],
                       bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
            }
        }

        // Atualiza física e desenha corpos celestes
        for (int i = 0; i < NUM_BODIES; i++)
        {
            if (i > 0)
            {
                draw_trail(&bodies[i]);
            }

            glColor3fv(bodies[i].color);
            draw_celestial(&bodies[i]);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
