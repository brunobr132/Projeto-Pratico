#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "mapa.h" // Posicao, Mapa, MAPA_LINHAS, MAPA_COLUNAS

#define CAPACIDADE_PILHA 3

// Estados possíveis de cada kit no mapa
typedef enum {
    KIT_NO_CHAO = 0,
    KIT_TRANSPORTADO = 1,
    KIT_ENTREGUE = 2
} EstadoKit;

// Representa cada kit médico espalhado pelo mapa ('a', 'b', 'c')
typedef struct {
    int id;               // Identificador único (0, 1, 2...)
    char tipo;            // 'a', 'b' ou 'c'
    Posicao pos_original; // Onde ele nasceu (para devolver se o jogador morrer)
    EstadoKit estado;     // 0 = no chão, 1 = na mochila, 2 = entregue no abrigo
} Kit;

// Representa o entregador (dados individuais)
typedef struct {
    Posicao pos_atual;
    Posicao pos_anterior; // Usada para detectar cruzamento com zumbis
    Posicao pos_inicial;  // Onde nasceu no mapa ('P')

    int vidas;                   // Começa com 3
    float tempo_acumulado;       // Controla o intervalo entre passos
    char mensagem_status[64];    // Mensagem curta (ex: "Carga cheia!")
} Entregador;

// Mochila: pilha LIFO de identificadores de kits (vetor fixo)
typedef struct {
    int ids[CAPACIDADE_PILHA];
    int topo; // -1 = vazia, 0 a 2 = itens
} PilhaKits;

// Comandos de jogo de um frame (separa a leitura do teclado da regra)
typedef struct {
    int dLinha;
    int dColuna;
    bool interagir;
} Comandos;

// --- FUNÇÕES DO MÓDULO ---

// Posiciona o entregador no 'P' (e remove o 'P' do terreno)
void inicializarPlayer(Entregador *player, Mapa *mapa);

// Aloca o vetor de 'total' kits e o preenche a partir do mapa (removendo as letras).
// Retorna false se faltar memória.
bool Criar_Kits(Kit **kits, int total, Mapa *mapa);

// Libera a memória alocada para o vetor de kits
void Liberar_Kits(Kit *kits);

// Intervalo entre passos conforme a quantidade de kits carregados
float obterIntervaloPasso(int quantidadeKits);

// Move o jogador respeitando paredes, portões e velocidade
void atualizarMovimentoPlayer(Entregador *player, const PilhaKits *pilha, const Mapa *mapa,
                              Comandos comandos, bool portoesAbertos, float deltaTime);

// Coleta kit no chão ou entrega no abrigo correspondente
void interagirComMapa(Entregador *player, PilhaKits *pilha, const Mapa *mapa, Kit *kits,
                      int totalKits, int *pontos, int *kitsPendentes);

// Reinicia posição do jogador e devolve kits da pilha ao chão (dano de zumbi)
void resetarPlayerAposDano(Entregador *player, PilhaKits *pilha, Kit *kits);

// Desenha o entregador e os kits que ainda estão no chão
void desenharPlayerEKits(const Entregador *player, const Kit *kits, int totalKits, int tileSize, int originX, int originY);

#endif // PLAYER_H
