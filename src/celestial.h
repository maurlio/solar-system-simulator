#ifndef CELESTIAL_H
#define CELESTIAL_H

#include <cglm/cglm.h>
#include <stdbool.h>

/*
 * Capacidade máxima de pontos no rastro visual da órbita
 */
#define MAX_TRAIL_POINTS 2000

/**
 * Estrutura que representa um corpo celeste na simulação.
 */
typedef struct
{
    vec3 position;
    vec3 velocity;
    float mass;
    float radius;
    char name[32];
    float color[3];
    bool has_rings;
    vec3 trail[MAX_TRAIL_POINTS]; /* Buffer circular para desenhar a rastro */
    int trail_head_index;
    int trail_length;
} Celestial;

#endif