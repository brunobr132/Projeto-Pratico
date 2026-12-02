#include "mapa.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Mapa *Criar_Mapa(int linhas, int colunas) {
    if (linhas <= 0 || colunas <= 0) {
        return NULL;
    }

    Mapa *mapa = calloc(1, sizeof(Mapa));
    if (!mapa) {
        return NULL;
    }

    mapa->linhas = linhas;
    mapa->colunas = colunas;
    mapa->celulas = calloc((size_t)linhas, sizeof(char *));
    if (!mapa->celulas) {
        Liberar_Mapa(mapa);
        return NULL;
    }

    for (int i = 0; i < linhas; i++) {
        mapa->celulas[i] = malloc((size_t)colunas + 1);
        if (!mapa->celulas[i]) {
            Liberar_Mapa(mapa); // free(NULL) nas linhas restantes e seguro
            return NULL;
        }
        memset(mapa->celulas[i], ' ', (size_t)colunas);
        mapa->celulas[i][colunas] = '\0';
    }

    return mapa;
}

void Liberar_Mapa(Mapa *mapa) {
    if (!mapa) {
        return;
    }
    if (mapa->celulas) {
        for (int i = 0; i < mapa->linhas; i++) {
            free(mapa->celulas[i]);
        }
        free(mapa->celulas);
    }
    free(mapa);
}

void Contar_Entidades_Mapa(const Mapa *mapa, int *totalEntregadores, int *totalKits, int *totalZumbis) {
    *totalEntregadores = 0;
    *totalKits = 0;
    *totalZumbis = 0;

    for (int i = 0; i < mapa->linhas; i++) {
        for (int j = 0; j < mapa->colunas; j++) {
            const char c = mapa->celulas[i][j];
            if (c == 'P') {
                (*totalEntregadores)++;
            } else if (c == 'a' || c == 'b' || c == 'c') {
                (*totalKits)++;
            } else if (c == 'Z') {
                (*totalZumbis)++;
            }
        }
    }
}

Mapa *carregarMapa(const char *arquivo) {
    if (!arquivo) {
        fprintf(stderr, "Erro: nome do arquivo do mapa não informado.\n");
        return NULL;
    }

    FILE *f = fopen(arquivo, "r");
    if (!f) {
        fprintf(stderr, "Erro: não foi possível abrir o arquivo do mapa '%s': %s\n",
                arquivo, strerror(errno));
        return NULL;
    }

    char linhaLimite[128];
    if (!fgets(linhaLimite, sizeof(linhaLimite), f)) {
        fprintf(stderr, "Erro: o arquivo do mapa '%s' está vazio.\n", arquivo);
        fclose(f);
        return NULL;
    }

    char *fimNumero;
    errno = 0;
    long tempoLimite = strtol(linhaLimite, &fimNumero, 10);
    while (isspace((unsigned char)*fimNumero)) {
        fimNumero++;
    }
    if (fimNumero == linhaLimite || errno == ERANGE ||
        tempoLimite <= 0 || tempoLimite > INT_MAX || *fimNumero != '\0') {
        fprintf(stderr,
                "Erro: a primeira linha do mapa '%s' deve conter um inteiro positivo.\n",
                arquivo);
        fclose(f);
        return NULL;
    }

    Mapa *m = Criar_Mapa(MAPA_LINHAS, MAPA_COLUNAS);
    if (!m) {
        fprintf(stderr, "Erro: não foi possível alocar memória para o mapa '%s'.\n",
                arquivo);
        fclose(f);
        return NULL;
    }

    for (int i = 0; i < m->linhas; i++) {
        char linha[MAPA_COLUNAS + 2];
        if (!fgets(linha, sizeof(linha), f)) {
            fprintf(stderr,
                    "Erro: o mapa '%s' não contém as 20 linhas esperadas.\n",
                    arquivo);
            Liberar_Mapa(m);
            fclose(f);
            return NULL;
        }

        size_t len = strlen(linha);
        while (len > 0 && (linha[len - 1] == '\n' || linha[len - 1] == '\r')) {
            len--;
        }
        if (len > (size_t)m->colunas) {
            len = (size_t)m->colunas;
        }
        memcpy(m->celulas[i], linha, len); // o restante ja esta com espacos
    }

// liberarMapa: liberar a memoria alocada para o mapa
void liberarMapa(Mapa *mapa){
    if (!mapa) return; // retorna se o mapa for NULL
    if (mapa->celulas) {
        for (int i = 0; i < mapa->linhas; i++) {
            free(mapa->celulas[i]);
        }
        free(mapa->celulas);
    } free(mapa);
}

// inicializarJogo: monta o nome mapa<N>.txt e chama carregarMapa