#ifndef PHYSICS_H
#define PHYSICS_H

#include "celestial.h"

/**
 * @brief Constantes físicas globais
 */
static const float GRAVITATIONAL_CONSTANT = 0.1f;
static const float PHYSICS_TIMESTEP = 0.001f;

/**
 * @brief Aplica atração gravitacional entre dois corpos.
 * @param a Corpo atrator (fonte da gravidade).
 * @param b Corpo atraído (sofre a força).
 * @param delta_time Delta tempo da simulação.
 */
void apply_gravity(Celestial *a, Celestial *b, float delta_time);

/**
 * @brief Integra a posição baseada na velocidade (Metodo Euler Semi-Implicito).
 * @param c Corpo a ser atualizado.
 * @param delta_time Delta tempo da simulação.
 */
void update_position(Celestial *c, float delta_time);

#endif