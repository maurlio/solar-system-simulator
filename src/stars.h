#ifndef STARS_H
#define STARS_H

/**
 * Inicializa o sistema de estrelas, gerando posições aleatórias.
 */
void stars_init(void);

/**
 * Renderiza o campo de estrelas.
 * Deve ser chamado antes dos objetos opacos ou com depth buffer configurado adequadamente.
 */
void stars_draw(void);

#endif