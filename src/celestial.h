#ifndef CELESTIAL_H
#define CELESTIAL_H

#include <cglm/cglm.h>
#include <stdbool.h>

#define MAX_TRAIL_POINTS 2000 // Número máximo de pontos na trilha

// Estrutura para representar um corpo celeste
typedef struct
{
    vec3 position;
    vec3 velocity;
    float color[3];

    float mass;
    float radius;

    char name[32];

    vec3 trail[MAX_TRAIL_POINTS];
    int trail_index;
    int trail_count;

    bool has_rings; // Indicador de anéis
} Celestial;

#endif