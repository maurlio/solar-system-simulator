#ifndef PHYSICS_H
#define PHYSICS_H

#include "celestial.h"

#define GRAVITATIONAL_CONSTANT 0.1f // Constante gravitacional para simulação
#define DELTA_TIME 0.001f           // Intervalo de tempo para cada atualização (60 FPS)

void apply_gravity(Celestial *a, Celestial *b);
void update_position(Celestial *c);

#endif