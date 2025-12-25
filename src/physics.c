#include "physics.h"
#include <math.h>

#define MIN_DISTANCE_SQUARED 16.0f // (4.0f * 4.0f) Previne singularidades e divisões por zero

// Aplica a força gravitacional do corpo 'a' sobre o corpo 'b'
void apply_gravity(Celestial *a, Celestial *b, float delta_time)
{
    vec3 difference;
    glm_vec3_sub(a->position, b->position, difference);
    
    float distance_squared = glm_vec3_norm2(difference);

    // Checagem de proximidade 
    if (distance_squared < MIN_DISTANCE_SQUARED)
        return;

    float distance = sqrtf(distance_squared);

    // F = G * m1 * m2 / r^2 
    // a = F / m2 = G * m1 / r^2

    float inverse_distance_cubed = 1.0f / (distance_squared * distance);
    float scalar = GRAVITATIONAL_CONSTANT * a->mass * inverse_distance_cubed * delta_time;
    
    // Aplica a alteração de velocidade diretamente (v = v + difference * scalar)
    glm_vec3_muladds(difference, scalar, b->velocity);
}

// Atualiza a posição de um corpo celeste com base em sua velocidade
void update_position(Celestial *c, float delta_time)
{
    // Integração Euler (p = p + v * dt)
    glm_vec3_muladds(c->velocity, delta_time, c->position);
}
