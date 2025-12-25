/**
 * @file renderer.c
 * @brief Implementações das funções de renderização.
 */
#include <GL/glew.h>
#include <GL/glu.h>
#include <stddef.h>
#include <math.h>
#include "renderer.h"

/**
 * @brief Definições de constantes para renderização.
 */
#define MASS_EMISSION_THRESHOLD 500.0f
#define SPHERE_SLICES 32
#define SPHERE_STACKS 32
#define RING_SEGMENTS 64
#define RING_LOOPS 1

/**
 * @brief Quadric compartilhado para evitar re-alocação a cada chamada.
 */
static GLUquadric *s_shared_quadric = NULL;

/**
 * @brief Garante que o Quadric esteja alocado.
 */
static inline GLUquadric *get_shared_quadric(void)
{
    if (__builtin_expect(s_shared_quadric == NULL, 0))
    {
        s_shared_quadric = gluNewQuadric();
        gluQuadricNormals(s_shared_quadric, GLU_SMOOTH);
        gluQuadricTexture(s_shared_quadric, GL_FALSE);
    }

    return s_shared_quadric;
}

/**
 * @brief Inicializa recursos estáticos de renderizador.
 */
void render_init(void)
{
    if (!s_shared_quadric)
    {
        s_shared_quadric = gluNewQuadric();
    }
}

/**
 * @brief Limpa recursos estáticos de renderizador.
 */
void render_cleanup(void)
{
    if (s_shared_quadric)
    {
        gluDeleteQuadric(s_shared_quadric);
        s_shared_quadric = NULL;
    }
}

/**
 * @brief Renderiza um corpo celeste na tela.
 * @param body Ponteiro para o corpo celeste a ser renderizado.
 */
void render_celestial(Celestial *body)
{
    if (!body)
        return;

    glPushMatrix();
    glTranslatef(body->position[0], body->position[1], body->position[2]);

    // Salva estado de iluminação e cor atual.
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glColor3fv(body->color);

    static const float no_emit[4] = {0.0f, 0.0f, 0.0f, 1.0f};

    // Emite luz própria no corpo celeste se massa for muito alta (ex: Sol)
    if (body->mass > MASS_EMISSION_THRESHOLD)
    {
        float emit[4] = {body->color[0], body->color[1], body->color[2], 1.0f};
        glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    }
    else
    {
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);
    }

    gluSphere(get_shared_quadric(), body->radius, SPHERE_SLICES, SPHERE_STACKS);

    if (body->has_rings)
    {
        glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
        render_rings(body->radius * 1.5f, body->radius * 2.5f, 0.7f, 0.6f, 0.5f);
    }

    glPopAttrib(); // Restaura iluminação e cor
    glPopMatrix();
}

/**
 * @brief Renderiza a trilha de um corpo celeste na tela.
 * @param body Ponteiro para o corpo celeste cuja trilha será renderizada.
 */
void render_trail(Celestial *body)
{
    if (!body || body->trail_count <= 0)
        return;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    glLineWidth(1.0f);

    glBegin(GL_LINE_STRIP);

    const int count = body->trail_count;
    const int current_index = body->trail_index;
    const float inv_count = 1.0f / (float)count;

    for (int i = 0; i < body->trail_count; i++)
    {
        int index = current_index - 1 - i;

        if (index < 0) {
            index += MAX_TRAIL_POINTS;
        }

        float alpha = 1.0f - (i * inv_count);
        glColor4f(0.3f, 0.3f, 0.3f, alpha);

        glVertex3fv(body->trail[index]);
    }

    glEnd();
    glPopAttrib();
}

/**
 * @brief Renderiza anéis ao redor de um corpo celeste.
 * @param inner_radius Raio interno dos anéis.
 * @param outer_radius Raio externo dos anéis.
 * @param color Vetor de 3 floats (RGB)
 */
void render_rings(float inner_radius, float outer_radius, float r, float g, float b)
{
    glPushMatrix();
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);

    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);

    glColor4f(r, g, b, 0.6f);
    gluDisk(get_shared_quadric(), inner_radius, outer_radius, 64, 1);

    glPopAttrib();
    glPopMatrix();
}
