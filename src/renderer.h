#ifndef RENDERER_H
#define RENDERER_H

#include "celestial.h"

/**
 * Inicializa recursos estáticos de renderizador.
 */
void renderer_init(void);

/**
 * Limpa recursos estáticos de renderizador.
 */
void renderer_terminate(void);

/**
 * Renderiza um corpo celeste na tela.
 */
void renderer_draw_celestial(const Celestial *body);

/**
 * Renderiza a trilha de um corpo celeste na tela.
 */
void renderer_draw_trail(const Celestial *body);

#endif
