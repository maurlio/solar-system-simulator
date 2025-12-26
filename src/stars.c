#include "stars.h"
#include <GL/glew.h>
#include <cglm/cglm.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

/**
 * Número total de estrelas no sistema.
 */
#define NUM_STARS 2000

/**
 * Raio da esfera de estrelas.
 */
#define STAR_FIELD_RADIUS 800.0f

/**
 * Valor de PI.
 */
#define PI 3.14159265359f

/**
 * Posições das estrelas.
 */
static vec3 star_positions[NUM_STARS];

void stars_init(void)
{
    srand((unsigned int)time(NULL));

    /* Gera posições aleatórias distribuídas uniformemente em uma esfera */
    for (int i = 0; i < NUM_STARS; i++)
    {
        /**
         * Distribuição uniforme sobre a superfície da esfera
         * Theta (azimute): [0, 2*PI]
         * Cos(phi) (elevação): [-1, 1]
         */

        float u1 = (float)rand() / RAND_MAX;
        float u2 = (float)rand() / RAND_MAX;

        float theta = 2.0 * PI * u1;
        float cos_phi = 1.0f - 2.0f * u2;
        float sin_phi = sqrtf(1.0f - cos_phi * cos_phi);

        star_positions[i][0] = STAR_FIELD_RADIUS * sin_phi * cosf(theta);
        star_positions[i][1] = STAR_FIELD_RADIUS * sin_phi * sinf(theta);
        star_positions[i][2] = STAR_FIELD_RADIUS * cos_phi;
    }
}

void stars_draw()
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_POINTS);

    for (int i = 0; i < NUM_STARS; i++)
    {
        glVertex3fv(star_positions[i]);
    }

    glEnd();
    glEnable(GL_DEPTH_TEST);
}
