#ifndef MAPA_H
#define MAPA_H

#include <stdbool.h>

#define MAPA_LINHAS 20
#define MAPA_COLUNAS 40
typedef struct {
    int linhas;
    int colunas;
    int tempoLimiteSegundos;
    char **celulas; // matriz que representa as celulas do mapa, celulas[linhas][colunas]
} Mapa;

// Posicao usada pelo entregador, pelos zumbis e pelos kits
typedef struct {
    int linha;  // indice y (linha) no mapa
    int coluna; // indice x (coluna) no mapa
} Posicao;

typedef struct {
    int linhas;
    int colunas;
    int tempoLimiteSegundos;
    char **celulas; // matriz dinamica: celulas[linha][coluna]
} Mapa;
// Carrega o limite em segundos da primeira linha e as 20 linhas de 40 caracteres.
// Retorna um ponteiro para o mapa carregado ou NULL em caso de erro.
Mapa* carregarMapa(const char* arquivo);

//liberar a memoria alocada para o mapa
void liberarMapa(Mapa* mapa);

// Aloca a matriz (preenchida com espacos). Retorna NULL se faltar memoria.
Mapa *Criar_Mapa(int linhas, int colunas);

// Libera a matriz e a estrutura. Aceita NULL.
void Liberar_Mapa(Mapa *mapa);

// Carrega o limite em segundos da primeira linha e as 20 linhas de 40 caracteres.
// Retorna um ponteiro para o mapa carregado ou NULL em caso de erro.
Mapa *carregarMapa(const char *arquivo);

// Conta entregadores ('P'), kits ('a', 'b', 'c') e zumbis ('Z') do mapa
void Contar_Entidades_Mapa(const Mapa *mapa, int *totalEntregadores, int *totalKits, int *totalZumbis);

#endif // MAPA_H
