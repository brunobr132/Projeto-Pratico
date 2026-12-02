#include "mapa.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void liberarMapaParcial(Mapa *mapa, int linhasAlocadas) {
    if (!mapa) {
        return;
    }

    for (int i = 0; i < linhasAlocadas; i++) {
        free(mapa->celulas[i]);
    }
    free(mapa->celulas);
    free(mapa);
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

    Mapa *m = malloc(sizeof(Mapa));
    if (!m) {
        fprintf(stderr, "Erro: não foi possível alocar memória para o mapa '%s'.\n",
                arquivo);
        fclose(f);
        return NULL;
    }

    m->linhas = 20;
    m->colunas = 40;
    m->tempoLimiteSegundos = (int)tempoLimite;
    m->celulas = calloc((size_t)m->linhas, sizeof(char *));
    if (!m->celulas) {
        fprintf(stderr, "Erro: não foi possível alocar memória para o mapa '%s'.\n",
                arquivo);
        free(m);
        fclose(f);
        return NULL;
    }

    for (int i = 0; i < m->linhas; i++) {
        m->celulas[i] = malloc((size_t)m->colunas + 2);
        if (!m->celulas[i]) {
            fprintf(stderr, "Erro: não foi possível alocar memória para o mapa '%s'.\n",
                    arquivo);
            liberarMapaParcial(m, i);
            fclose(f);
            return NULL;
        }

        if (!fgets(m->celulas[i], m->colunas + 2, f)) {
            fprintf(stderr,
                    "Erro: o mapa '%s' não contém as 20 linhas esperadas.\n",
                    arquivo);
            liberarMapaParcial(m, i + 1);
            fclose(f);
            return NULL;
        }

        size_t len = strlen(m->celulas[i]);
        while (len > 0 &&
               (m->celulas[i][len - 1] == '\n' || m->celulas[i][len - 1] == '\r')) {
            m->celulas[i][--len] = '\0';
        }
        while (len < (size_t)m->colunas) {
            m->celulas[i][len++] = ' ';
        }
        m->celulas[i][m->colunas] = '\0';
    }

    fclose(f);
    return m;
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