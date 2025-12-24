#ifndef CELESTIAL_H
#define CELESTIAL_H

#include <cglm/cglm.h>

#define MAX_TRAIL_POINTS 2000 // Número máximo de pontos na trilha

// Estrutura para representar um corpo celeste
typedef struct
{
    char name[32];
    float mass;
    vec3 position;
    vec3 velocity;
    float radius;
    float color[3];
    vec3 trail[MAX_TRAIL_POINTS];
    int trail_index;
    int trail_count;
    int has_rings; // Indicador de anéis
} Celestial;

#endif