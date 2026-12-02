#ifndef mapa_h
#define mapa_h

#include <stdbool.h>

#define MAPA_LINHAS 20
#define MAPA_COLUNAS 40

typedef struct {
    int linha; // representa o indice do y(linha) no mapa
    int coluna; // representa o indice do x(coluna) no mapa
} Posicao;

typedef struct {
    int linhas;
    int colunas;
    int tempoLimiteSegundos;
    char **celulas; // matriz dinamica: celulas[linha][coluna]
} Mapa;

// Desenhar o mapa na tela usando ncurses.




#endif // mapa_h