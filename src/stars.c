/**
 * @file stars.c
 * @brief Implementação do sistema de estrelas.
 */
#include "stars.h"

#include <GL/glew.h>
#include <cglm/cglm.h>

#include <stdlib.h>
#include <time.h>
#include <math.h>

/**
 * @brief Número total de estrelas no sistema.
 */
#define NUM_STARS 2000

/**
 * @brief Posições das estrelas.
 */
static vec3 star_positions[NUM_STARS];

/**
 * @brief Inicializa o sistema de estrelas.
 */
void stars_init()
{
    srand(time(NULL));

    // Gera posições aleatórias para as estrelas em uma esfera ao redor da cena 3D
    for (int i = 0; i < NUM_STARS; i++)
    {
        float theta = ((float)rand() / RAND_MAX) * 2.0f * 3.14159f;
        float cos_phi = 1.0f - 2.0f * ((float)rand() / RAND_MAX);
        float sin_phi = sqrtf(1.0f - cos_phi * cos_phi);
        float radius = 800.0f;

        star_positions[i][0] = radius * sin_phi * cosf(theta);
        star_positions[i][1] = radius * sin_phi * sinf(theta);
        star_positions[i][2] = radius * cos_phi;
    }
    
}

/**
 * @brief Renderiza as estrelas no fundo.
 */
void stars_draw()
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
