#include "physics.h"
#include <math.h>

/**
 * Distância mínima ao quadrado para evitar singularidades (divisões por zero).
 * Equivalente a 4.0f * 4.0f.
 */
#define MIN_DISTANCE_SQUARED 16.0f //

void physics_apply_gravity(Celestial *a, Celestial *b, float delta_time)
{
    vec3 direction_vector;
    glm_vec3_sub(a->position, b->position, direction_vector); /* atrator(a) - corpo(b) */

    float distance_squared = glm_vec3_norm2(direction_vector); /* (r^2) */
    if (distance_squared < MIN_DISTANCE_SQUARED)
        return;

    /**
     * Fórmula Gravitacional: F = G * (m1 * m2) / r^2
     * Aceleração resultante no 'atrator': a = F / m2 = G * m1 / r^2
     * Variação de velocidade (delta_tempo): dv = a * dt
     */
    float distance = sqrtf(distance_squared);
    float inverse_distance_cubed = 1.0f / (distance_squared * distance);
    float acceleration_scalar = GRAVITATIONAL_CONSTANT * a->mass * inverse_distance_cubed * delta_time;

    /* Aplica aceleração (velocidade += diferença * scalar) */
    glm_vec3_muladds(direction_vector, acceleration_scalar, b->velocity);
}

void physics_integrate(Celestial *c, float delta_time)
{
    /* Integração Euler (posição += velocidade * delta_tempo) */
    glm_vec3_muladds(c->velocity, delta_time, c->position);
}
