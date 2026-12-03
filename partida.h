#ifndef PARTIDA_H
#define PARTIDA_H

#include <stdbool.h>
#include "mapa.h"
#include "player.h"
#include "zumbi.h"

#define TOTAL_FASES 3
#define VIDAS_INICIAIS 3
#define TEMPO_PORTAO_ABERTO 4.0f
#define TEMPO_PORTAO_FECHADO 4.0f
#define CICLO_PORTOES (TEMPO_PORTAO_ABERTO + TEMPO_PORTAO_FECHADO)

typedef enum {
    PARTIDA_EM_ANDAMENTO,
    PARTIDA_FASE_CONCLUIDA,
    PARTIDA_VITORIA,
    PARTIDA_DERROTA
} StatusPartida;

// Todo o estado de uma partida. Partida zerada ({0}) = nenhuma partida ativa.
typedef struct {
    Mapa *mapa;            // terreno (dinamico)
    Entregador entregador;
    Zumbi *zumbis;         // vetor dinamico
    int totalZumbis;
    Kit *kits;             // vetor dinamico
    int totalKits;
    PilhaKits pilha;       // vetor fixo de identificadores
    int kitsPendentes;

    int fase;
    int pontos;
    int pontosEntrada;     // pontuacao ao entrar na fase

    float tempoRestante;   // segundos restantes na fase
    float tempoCiclo;      // posicao dentro do ciclo dos portoes

    StatusPartida status;
    bool bloqueadoNaSaida; // tentou sair com entregas pendentes
} Partida;

// Carrega a fase a partir de mapa<N>.txt. Com preservarProgresso, mantem vidas e pontos.
// Em caso de falha retorna false e NAO altera a partida atual.
bool Iniciar_Fase(Partida *partida, int fase, bool preservarProgresso);

// Avanca a simulacao em deltaTime segundos
void Atualizar_Partida(Partida *partida, Comandos comandos, float deltaTime);

bool Portoes_Abertos(const Partida *partida);
float Tempo_Restante_Portoes(const Partida *partida);

// Libera todos os recursos e zera a estrutura (pode ser chamada mais de uma vez)
void Liberar_Partida(Partida *partida);

#endif // PARTIDA_H
