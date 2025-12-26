#ifndef PHYSICS_H
#define PHYSICS_H

#include "celestial.h"

/**
 * Constante gravitacional (G) ajustada para a escala da simulação.
 */
static const float GRAVITATIONAL_CONSTANT = 0.1f;

/**
 * Passo de tempo fixo para a física (delta_time).
 */
static const float PHYSICS_TIMESTEP = 0.001f;

/**
 * Aplica atração gravitacional entre dois corpos.
 * Calcula a força que 'attractor' exerce sobre 'body' e atualiza a velocidade de 'body'.
 */
void physics_apply_gravity(Celestial *a, Celestial *b, float delta_time);

/**
 * Atualiza a posição de um corpo baseada em sua velocidade atual.
 * Utiliza metodo Euler Semi-Implicito.
 */
void physics_integrate(Celestial *c, float delta_time);

#endif