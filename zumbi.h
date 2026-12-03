#ifndef ZUMBI_H
#define ZUMBI_H

#include <stdbool.h>
#include "mapa.h"   // Posicao { int linha; int coluna; }
#include "player.h" // Entregador, Kit, PilhaKits

#define INTERVALO_PASSO_ZUMBI 0.50f // 2 blocos por segundo (0.5s por celula)

typedef struct {
    Posicao pos_atual;
    Posicao pos_anterior;
    Posicao pos_inicial;
    int direcao;          // 0: cima, 1: baixo, 2: esquerda, 3: direita
    float tempo_acumulado;
} Zumbi;

// Aloca o vetor de 'total' zumbis a partir dos 'Z' do mapa (removendo-os do terreno).
// Retorna false se faltar memória.
bool Criar_Zumbis(Zumbi **zumbis, int total, Mapa *mapa);

// Libera o vetor dinâmico de zumbis
void Liberar_Zumbis(Zumbi *zumbis);

// Atualiza o movimento dos zumbis perseguindo alvoPlayer a cada 0.5s
void atualizarZumbis(
    Zumbi *zumbis,
    int totalZumbis,
    const Mapa *mapa,
    bool portoesAbertos,
    Posicao alvoPlayer,
    float deltaTime
);

// Verifica colisao (mesma celula ou cruzamento) entre o jogador e qualquer zumbi.
// Se houver colisao, aplica dano (-1 vida), devolve kits da pilha ao chao e reseta posicoes.
// Retorna true se o jogador perdeu todas as vidas (Game Over).
bool verificarColisaoZumbis(Entregador *player, PilhaKits *pilha, int *pontos, Kit *kits,
                            Zumbi *zumbis, int totalZumbis);

// Reseta todos os zumbis para pos_inicial e zera o temporizador de 0.5s
void resetarZumbisAposDano(Zumbi *zumbis, int totalZumbis);

// Desenha os zumbis por cima do mapa
void desenharZumbis(const Zumbi *zumbis, int totalZumbis, int tileSize, int originX, int originY);

#endif // ZUMBI_H
