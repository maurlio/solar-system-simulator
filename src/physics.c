#include "physics.h"
#include <math.h>

// Aplica a força gravitacional do corpo 'a' sobre o corpo 'b'
void apply_gravity(Celestial *a, Celestial *b)
{
    vec3 difference;
    glm_vec3_sub(b->position, a->position, difference);
    float distance = glm_vec3_norm(difference);

    if (distance < 2.0f)
        return; // Evita divisão por zero

    // Calcula a magnetude da aceleração gravitacional: a = (G * M) / r^2
    float acceleration_magnitude = GRAVITATIONAL_CONSTANT * a->mass / (distance * distance);

    // Calcula a direção da força gravitacional
    vec3 force_direction; 
    glm_vec3_normalize_to(difference, force_direction);

    // Calcula o vetor de aceleração
    vec3 acceleration_vector;
    glm_vec3_scale(force_direction, -acceleration_magnitude, acceleration_vector);

    // Atualiza a velocidade do corpo b: v = v + a * delta_tempo
    vec3 velocity_change;
    glm_vec3_scale(acceleration_vector, DELTA_TIME, velocity_change);

    glm_vec3_add(b->velocity, velocity_change, b->velocity);
}

// Atualiza a posição de um corpo celeste com base em sua velocidade
void update_position(Celestial *c)
{
    vec3 displacement; // Deslocamento = velocidade * delta_tempo
    glm_vec3_scale(c->velocity, DELTA_TIME, displacement);
    glm_vec3_add(c->position, displacement, c->position);
}
