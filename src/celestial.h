#ifndef CELESTIAL_H
#define CELESTIAL_H

#include <cglm/cglm.h>

// Estrutura para representar um corpo celeste
typedef struct
{
    char name[32];
    float mass;
    vec3 position;
    vec3 velocity;
    float radius;
    float color[3];
} Celestial;

#endif