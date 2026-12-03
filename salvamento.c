/*
 * Formato do save.bin (versao 1). Inteiros int32 e reais float, campo a campo:
 * nenhum ponteiro, nenhuma struct crua e nenhum horario absoluto vai para o disco.
 *
 *   "ZSAV", versao
 *   fase, linhas, colunas, tempo limite, terreno (linhas x colunas bytes)
 *   entregador: posicoes atual/anterior/inicial, vidas, intervalo parcial
 *   pontos, pontos de entrada, kits pendentes, tempo restante, ciclo dos portoes
 *   quantidade de zumbis + (atual, anterior, inicial, direcao, intervalo parcial)
 *   quantidade de kits + (id, tipo, posicao original, estado)
 *   pilha: quantidade + identificadores, da base para o topo
 */
#include "salvamento.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTIDADES (MAPA_LINHAS * MAPA_COLUNAS)
#define MAX_TEXTO_CAMINHO 512

/* ---------- escrita: 'ok' vira false na primeira falha ---------- */

static void gravarBytes(FILE *f, const void *dados, size_t n, bool *ok) {
    if (*ok && fwrite(dados, 1, n, f) != n) {
        *ok = false;
    }
}

static void gravarInt(FILE *f, int valor, bool *ok) {
    const int32_t v = valor;
    gravarBytes(f, &v, sizeof(v), ok);
}

static void gravarFloat(FILE *f, float valor, bool *ok) {
    gravarBytes(f, &valor, sizeof(valor), ok);
}

static void gravarPosicao(FILE *f, Posicao p, bool *ok) {
    gravarInt(f, p.linha, ok);
    gravarInt(f, p.coluna, ok);
}

/* ---------- leitura ---------- */

static void lerBytes(FILE *f, void *dados, size_t n, bool *ok) {
    if (*ok && fread(dados, 1, n, f) != n) {
        *ok = false;
    }
}

static int lerInt(FILE *f, bool *ok) {
    int32_t v = 0;
    lerBytes(f, &v, sizeof(v), ok);
    return *ok ? (int)v : 0;
}

static float lerFloat(FILE *f, bool *ok) {
    float v = 0.0f;
    lerBytes(f, &v, sizeof(v), ok);
    return *ok ? v : 0.0f;
}

static Posicao lerPosicao(FILE *f, bool *ok) {
    Posicao p;
    p.linha = lerInt(f, ok);
    p.coluna = lerInt(f, ok);
    return p;
}

static void escreverPartida(FILE *f, const Partida *p, bool *ok) {
    gravarBytes(f, ASSINATURA_SALVAMENTO, 4, ok);
    gravarInt(f, VERSAO_SALVAMENTO, ok);

    gravarInt(f, p->fase, ok);
    gravarInt(f, p->mapa->linhas, ok);
    gravarInt(f, p->mapa->colunas, ok);
    gravarInt(f, p->mapa->tempoLimiteSegundos, ok);
    for (int i = 0; i < p->mapa->linhas; i++) {
        gravarBytes(f, p->mapa->celulas[i], (size_t)p->mapa->colunas, ok);
    }

    gravarPosicao(f, p->entregador.pos_atual, ok);
    gravarPosicao(f, p->entregador.pos_anterior, ok);
    gravarPosicao(f, p->entregador.pos_inicial, ok);
    gravarInt(f, p->entregador.vidas, ok);
    gravarFloat(f, p->entregador.tempo_acumulado, ok);

    gravarInt(f, p->pontos, ok);
    gravarInt(f, p->pontosEntrada, ok);
    gravarInt(f, p->kitsPendentes, ok);
    gravarFloat(f, p->tempoRestante, ok);
    gravarFloat(f, p->tempoCiclo, ok);

    gravarInt(f, p->totalZumbis, ok);
    for (int i = 0; i < p->totalZumbis; i++) {
        const Zumbi *z = &p->zumbis[i];
        gravarPosicao(f, z->pos_atual, ok);
        gravarPosicao(f, z->pos_anterior, ok);
        gravarPosicao(f, z->pos_inicial, ok);
        gravarInt(f, z->direcao, ok);
        gravarFloat(f, z->tempo_acumulado, ok);
    }

    gravarInt(f, p->totalKits, ok);
    for (int i = 0; i < p->totalKits; i++) {
        const Kit *k = &p->kits[i];
        gravarInt(f, k->id, ok);
        gravarInt(f, k->tipo, ok);
        gravarPosicao(f, k->pos_original, ok);
        gravarInt(f, (int)k->estado, ok);
    }

    gravarInt(f, p->pilha.topo + 1, ok);
    for (int i = 0; i <= p->pilha.topo; i++) {
        gravarInt(f, p->pilha.ids[i], ok);
    }
}

// Troca 'destino' por 'temporario'. No Windows o rename nao sobrescreve,
// entao o save antigo e guardado em .bak ate a troca terminar.
static bool substituirArquivo(const char *temporario, const char *destino) {
    if (rename(temporario, destino) == 0) {
        return true;
    }

    char copia[MAX_TEXTO_CAMINHO];
    snprintf(copia, sizeof(copia), "%s.bak", destino);
    remove(copia);
    if (rename(destino, copia) != 0) {
        return false;
    }
    if (rename(temporario, destino) != 0) {
        rename(copia, destino); // devolve o save antigo
        return false;
    }
    remove(copia);
    return true;
}

ResultadoSalvamento Salvar_Partida(const Partida *partida, const char *arquivo) {
    if (!partida || !partida->mapa || partida->status != PARTIDA_EM_ANDAMENTO) {
        return SALVAMENTO_ERRO_DADOS;
    }

    char temporario[MAX_TEXTO_CAMINHO];
    snprintf(temporario, sizeof(temporario), "%s.tmp", arquivo);

    FILE *f = fopen(temporario, "wb");
    if (!f) {
        return SALVAMENTO_ERRO_ABRIR;
    }

    bool ok = true;
    escreverPartida(f, partida, &ok);
    if (fclose(f) != 0) {
        ok = false; // o disco pode falhar so ao descarregar o buffer
    }

    if (!ok || !substituirArquivo(temporario, arquivo)) {
        remove(temporario);
        return SALVAMENTO_ERRO_GRAVAR;
    }
    return SALVAMENTO_OK;
}

ResultadoSalvamento Reconstruir_Partida(Partida *destino, FILE *f) {
    bool ok = true;
    char assinatura[4] = {0};

    lerBytes(f, assinatura, sizeof(assinatura), &ok);
    const int versao = lerInt(f, &ok);
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (memcmp(assinatura, ASSINATURA_SALVAMENTO, 4) != 0 || versao != VERSAO_SALVAMENTO) {
        return SALVAMENTO_ERRO_FORMATO;
    }

    destino->fase = lerInt(f, &ok);
    const int linhas = lerInt(f, &ok);
    const int colunas = lerInt(f, &ok);
    const int tempoLimite = lerInt(f, &ok);
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (linhas != MAPA_LINHAS || colunas != MAPA_COLUNAS) {
        return SALVAMENTO_ERRO_DADOS;
    }

    destino->mapa = Criar_Mapa(linhas, colunas);
    if (!destino->mapa) {
        return SALVAMENTO_ERRO_MEMORIA;
    }
    destino->mapa->tempoLimiteSegundos = tempoLimite;
    for (int i = 0; i < linhas; i++) {
        lerBytes(f, destino->mapa->celulas[i], (size_t)colunas, &ok);
    }

    destino->entregador.pos_atual = lerPosicao(f, &ok);
    destino->entregador.pos_anterior = lerPosicao(f, &ok);
    destino->entregador.pos_inicial = lerPosicao(f, &ok);
    destino->entregador.vidas = lerInt(f, &ok);
    destino->entregador.tempo_acumulado = lerFloat(f, &ok);

    destino->pontos = lerInt(f, &ok);
    destino->pontosEntrada = lerInt(f, &ok);
    destino->kitsPendentes = lerInt(f, &ok);
    destino->tempoRestante = lerFloat(f, &ok);
    destino->tempoCiclo = lerFloat(f, &ok);

    // A quantidade e conferida ANTES de alocar
    const int totalZumbis = lerInt(f, &ok);
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (totalZumbis < 0 || totalZumbis > MAX_ENTIDADES) {
        return SALVAMENTO_ERRO_DADOS;
    }
    if (totalZumbis > 0) {
        destino->zumbis = calloc((size_t)totalZumbis, sizeof(Zumbi));
        if (!destino->zumbis) {
            return SALVAMENTO_ERRO_MEMORIA;
        }
    }
    destino->totalZumbis = totalZumbis;
    for (int i = 0; i < totalZumbis; i++) {
        Zumbi *z = &destino->zumbis[i];
        z->pos_atual = lerPosicao(f, &ok);
        z->pos_anterior = lerPosicao(f, &ok);
        z->pos_inicial = lerPosicao(f, &ok);
        z->direcao = lerInt(f, &ok);
        z->tempo_acumulado = lerFloat(f, &ok);
    }

    const int totalKits = lerInt(f, &ok);
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (totalKits < 0 || totalKits > MAX_ENTIDADES) {
        return SALVAMENTO_ERRO_DADOS;
    }
    if (totalKits > 0) {
        destino->kits = calloc((size_t)totalKits, sizeof(Kit));
        if (!destino->kits) {
            return SALVAMENTO_ERRO_MEMORIA;
        }
    }
    destino->totalKits = totalKits;
    for (int i = 0; i < totalKits; i++) {
        Kit *k = &destino->kits[i];
        k->id = lerInt(f, &ok);
        const int tipo = lerInt(f, &ok);
        k->tipo = (tipo == 'a' || tipo == 'b' || tipo == 'c') ? (char)tipo : '?';
        k->pos_original = lerPosicao(f, &ok);
        k->estado = (EstadoKit)lerInt(f, &ok);
    }

    const int carregados = lerInt(f, &ok);
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (carregados < 0 || carregados > CAPACIDADE_PILHA) {
        return SALVAMENTO_ERRO_DADOS;
    }
    destino->pilha.topo = carregados - 1;
    for (int i = 0; i < carregados; i++) {
        destino->pilha.ids[i] = lerInt(f, &ok);
    }
    if (!ok) {
        return SALVAMENTO_ERRO_LER;
    }
    if (fgetc(f) != EOF) {
        return SALVAMENTO_ERRO_DADOS; // sobrou conteudo
    }

    destino->status = PARTIDA_EM_ANDAMENTO;
    strcpy(destino->entregador.mensagem_status, "Partida carregada.");
    return SALVAMENTO_OK;
}

static bool posicaoValida(const Mapa *mapa, Posicao p) {
    return p.linha >= 0 && p.linha < mapa->linhas &&
           p.coluna >= 0 && p.coluna < mapa->colunas &&
           mapa->celulas[p.linha][p.coluna] != '#';
}

// Comparacoes com NaN sao falsas, entao NaN e rejeitado
static bool noIntervalo(float valor, float minimo, float maximo) {
    return valor >= minimo && valor <= maximo;
}

bool Validar_Salvamento(const Partida *p) {
    if (!p || !p->mapa) {
        return false;
    }
    if (p->fase < 1 || p->fase > TOTAL_FASES || p->mapa->tempoLimiteSegundos <= 0) {
        return false;
    }
    for (int i = 0; i < p->mapa->linhas; i++) {
        for (int j = 0; j < p->mapa->colunas; j++) {
            const char c = p->mapa->celulas[i][j];
            if (c == '\0' || !strchr(" #DSABC", c)) {
                return false;
            }
        }
    }

    const Entregador *e = &p->entregador;
    if (!posicaoValida(p->mapa, e->pos_atual) || !posicaoValida(p->mapa, e->pos_anterior) ||
        !posicaoValida(p->mapa, e->pos_inicial)) {
        return false;
    }
    if (e->vidas < 1 || e->vidas > VIDAS_INICIAIS || p->pontos < 0 || p->pontosEntrada < 0) {
        return false;
    }
    if (!noIntervalo(e->tempo_acumulado, 0.0f, obterIntervaloPasso(CAPACIDADE_PILHA)) ||
        !(p->tempoRestante > 0.0f) ||
        !(p->tempoRestante <= (float)p->mapa->tempoLimiteSegundos) ||
        !(p->tempoCiclo >= 0.0f && p->tempoCiclo < CICLO_PORTOES)) {
        return false;
    }

    for (int i = 0; i < p->totalZumbis; i++) {
        const Zumbi *z = &p->zumbis[i];
        if (!posicaoValida(p->mapa, z->pos_atual) || !posicaoValida(p->mapa, z->pos_anterior) ||
            !posicaoValida(p->mapa, z->pos_inicial) || z->direcao < -1 || z->direcao > 3 ||
            !noIntervalo(z->tempo_acumulado, 0.0f, INTERVALO_PASSO_ZUMBI)) {
            return false;
        }
    }

    int naoEntregues = 0;
    int transportados = 0;
    for (int i = 0; i < p->totalKits; i++) {
        const Kit *k = &p->kits[i];
        // o id e usado como indice do vetor
        if (k->id != i || k->tipo == '?' || !posicaoValida(p->mapa, k->pos_original) ||
            (int)k->estado < KIT_NO_CHAO || (int)k->estado > KIT_ENTREGUE) {
            return false;
        }
        naoEntregues += k->estado != KIT_ENTREGUE;
        transportados += k->estado == KIT_TRANSPORTADO;
    }

    if (p->kitsPendentes != naoEntregues || transportados != p->pilha.topo + 1) {
        return false;
    }
    for (int i = 0; i <= p->pilha.topo; i++) {
        const int id = p->pilha.ids[i];
        if (id < 0 || id >= p->totalKits || p->kits[id].estado != KIT_TRANSPORTADO) {
            return false;
        }
        for (int j = 0; j < i; j++) {
            if (p->pilha.ids[j] == id) {
                return false;
            }
        }
    }
    return true;
}

void Liberar_Estado_Anterior(Partida *partida) {
    Liberar_Partida(partida);
}

ResultadoSalvamento Carregar_Partida(Partida *partida, const char *arquivo) {
    FILE *f = fopen(arquivo, "rb");
    if (!f) {
        return SALVAMENTO_ERRO_ABRIR;
    }

    Partida temporaria = {0};
    ResultadoSalvamento resultado = Reconstruir_Partida(&temporaria, f);
    fclose(f);

    if (resultado == SALVAMENTO_OK && !Validar_Salvamento(&temporaria)) {
        resultado = SALVAMENTO_ERRO_DADOS;
    }
    if (resultado != SALVAMENTO_OK) {
        Liberar_Partida(&temporaria);
        return resultado;
    }

    Liberar_Estado_Anterior(partida);
    *partida = temporaria;
    return SALVAMENTO_OK;
}

const char *Mensagem_Salvamento(ResultadoSalvamento resultado) {
    switch (resultado) {
        case SALVAMENTO_OK:           return "Operacao concluida.";
        case SALVAMENTO_ERRO_ABRIR:   return "Erro: nao foi possivel abrir o save.";
        case SALVAMENTO_ERRO_GRAVAR:  return "Erro: falha ao gravar o save.";
        case SALVAMENTO_ERRO_LER:     return "Erro: save incompleto.";
        case SALVAMENTO_ERRO_FORMATO: return "Erro: formato ou versao de save desconhecido.";
        case SALVAMENTO_ERRO_DADOS:   return "Erro: dados invalidos no save.";
        case SALVAMENTO_ERRO_MEMORIA: return "Erro: memoria insuficiente.";
    }
    return "Erro desconhecido.";
}
