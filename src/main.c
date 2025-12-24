#include <GL/glew.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <stdio.h>
#include <time.h>
#include "celestial.h"
#include "physics.h"
#include <string.h>

#define NUM_BODIES 7 // Sol, Terra, Mercurio, Vênus, Marte, Júpiter e Saturno
#define NUM_STARS 2000

void draw_celestial(Celestial *body);
void draw_trail(Celestial *body);
void draw_rings(float inner_radius, float outer_radius, float r, float g, float b);

// Variaveis de controle da câmera
float camera_distance = 20.0f;
float camera_horizontal_angle = 0.0f;
float camera_vertical_angle = 0.0f;
double last_x, last_y;
int mouse_pressed = 0;

// Função de callback para movimentação do mouse
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    (void)window;
    (void)xoffset;

    camera_distance -= (float)yoffset * 2.0f;

    if (camera_distance < 2.0f)
        camera_distance = 2.0f;
    if (camera_distance > 200.0f)
        camera_distance = 200.0f;
}

// Função de callback para posição do cursor
void cursor_position_callback(GLFWwindow *window, double xpos, double ypos)
{
    (void)window;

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
    (void)window;
    (void)mods;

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

    gluPerspective(45.0, (double)width / (double)height, 0.01, 1000.0);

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

// Posições das estrelas de fundo
vec3 star_positions[NUM_STARS];

// Inicializa posições aleatórias para as estrelas de fundo
void init_stars()
{
    srand(time(NULL));

    for (int i = 0; i < NUM_STARS; i++)
    {
        // Angulo horizontal aleatório entre 0 e 360 graus
        float theta = ((float)rand() / (float)RAND_MAX) * 2.0f * 3.14159f;

        // Angulo vertical corrido para distribuição de todas a esfera
        float cos_phi = 1.0f - 2.0f * ((float)rand() / (float)RAND_MAX);
        float sin_phi = sqrtf(1.0f - cos_phi * cos_phi);

        // Raio fixo para as estrelas não interferirem nos corpos celestes
        float radius = 800.0f;

        star_positions[i][0] = radius * sin_phi * cosf(theta);
        star_positions[i][1] = radius * sin_phi * sinf(theta);
        star_positions[i][2] = radius * cos_phi;
    }
}

// Desenha as estrelas de fundo
void draw_stars()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glPointSize(1.2f);
    glBegin(GL_POINTS);

    // Desenha cada estrela com brilho variável
    for (int i = 0; i < NUM_STARS; i++)
    {
        float brightness = 0.4f + ((float)(rand() % 10) / 20.0f);
        glColor3f(brightness, brightness, brightness);
        glVertex3fv(star_positions[i]);
    }

    glEnd();
    glEnable(GL_DEPTH_TEST);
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

    // Configura callbacks
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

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
        setup_matrices(width, height);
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
            printf("Distância da câmera: %.2f | Zoom: Scroll \n", camera_distance);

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
