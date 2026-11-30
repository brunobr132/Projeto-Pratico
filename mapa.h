#ifndef mapa_h
#define mapa_h

typedef struct {
    int linhas;
    int colunas;
    int tempoLimiteSegundos;
    char **celulas; // matriz que representa as celulas do mapa, celulas[linhas][colunas]
} Mapa;

typedef struct {
    int linha; // representa o indice do y(linha) no mapa
    int coluna; // representa o indice do x(coluna) no mapa
} Posicao;

// Carrega o limite em segundos da primeira linha e as 20 linhas de 40 caracteres.
// Retorna um ponteiro para o mapa carregado ou NULL em caso de erro.
Mapa* carregarMapa(const char* arquivo);

//liberar a memoria alocada para o mapa
void liberarMapa(Mapa* mapa);

// Desenhar o mapa na tela usando ncurses.




#endif // mapa_h