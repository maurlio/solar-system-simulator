/**
 * @file renderer.h
 * @brief Declarações para o sistema de renderização.
 */
#ifndef RENDERER_H
#define RENDERER_H

#include "celestial.h"

/**
 * @brief Inicializa recursos estáticos de renderizador.
 */
void render_init();

/**
 * @brief Limpa recursos estáticos de renderizador.
 */
void render_cleanup();

/**
 * * @brief Renderiza um corpo celeste na tela.
 * @param body Referência para o corpo celeste a ser renderizado.
 */
void render_celestial(Celestial *body);

/**
 * @brief Renderiza a trilha de um corpo celeste na tela.
 * @param body Referência para o corpo celeste cuja trilha será renderizada.
 */
void render_trail(Celestial *body);

/**
 * @brief Renderiza anéis ao redor de um corpo celeste.
 * @param inner_radius Raio interno dos anéis.
 * @param outer_radius Raio externo dos anéis.
 * @param r Componente vermelha da cor dos anéis.
 * @param g Componente verde da cor dos anéis.
 * @param b Componente azul da cor dos anéis.
 */
void render_rings(float inner_radius, float outer_radius, float r, float g, float b);

#endif 
