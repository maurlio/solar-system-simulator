#include "physics.h"
#include <math.h>

// Aplica a força gravitacional entre dois corpos celestes
void apply_gravity(Celestial *a, Celestial *b)
{
    vec3 difference;
    glm_vec3_sub(b->position, a->position, difference);
    float distance = glm_vec3_norm(difference);

    // Evita divisão por zero ou forças extremamente altas em distâncias muito pequenas
    if (distance < 3.0f)
        distance = 3.0f; // Evita singularidade
    

    // Cálculo da força gravitacional 
    float force_magnitude = (GRAVITATIONAL_CONSTANT * a->mass * b->mass) / (distance * distance);

    vec3 force_direction;
    glm_vec3_normalize_to(difference, force_direction);

    // Atualiza a velocidade do corpo 'b' com base na força aplicada (direção oposta)
    vec3 acceleration_b;
    glm_vec3_scale(force_direction, -force_magnitude / b->mass, acceleration_b);
    glm_vec3_add(b->velocity, acceleration_b, b->velocity);
}

// Atualiza a posição de um corpo celeste com base em sua velocidade
void update_position(Celestial *c)
{
    vec3 displacement; // Deslocamento = velocidade * delta_tempo
    glm_vec3_scale(c->velocity, DELTA_TIME, displacement);
    glm_vec3_add(c->position, displacement, c->position);
}
