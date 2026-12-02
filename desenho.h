#ifndef DESENHO_H
#define DESENHO_H

#include "partida.h"

#define TILE 20
#define SCREEN_WIDTH (MAPA_COLUNAS * TILE)
#define SCREEN_HEIGHT (MAPA_LINHAS * 23)
#define MAP_ORIGIN_X ((SCREEN_WIDTH - MAPA_COLUNAS * TILE) / 2)
#define MAP_ORIGIN_Y 0
#define HUD_HEIGHT 60

// Desenha mapa, entidades, avisos e HUD de uma partida ativa
void Desenhar_Partida(const Partida *partida);

#endif // DESENHO_H
