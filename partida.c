#include "partida.h"
#include <math.h>
#include <stdio.h>

static const char *arquivoDaFase(int fase) {
    switch (fase) {
        case 1: return "mapa1.txt";
        case 2: return "mapa2.txt";
        case 3: return "mapa3.txt";
        default: return NULL;
    }
}

bool Iniciar_Fase(Partida *partida, int fase, bool preservarProgresso) {
    if (!arquivoDaFase(fase)) {
        return false;
    }

    // Monta tudo em uma partida temporaria; so substitui a atual se der certo
    Partida nova = {0};
    nova.mapa = carregarMapa(arquivoDaFase(fase));
    if (!nova.mapa) {
        return false;
    }

    int totalEntregadores = 0;
    Contar_Entidades_Mapa(nova.mapa, &totalEntregadores, &nova.totalKits, &nova.totalZumbis);
    if (totalEntregadores != 1) {
        fprintf(stderr, "Erro: o mapa da fase %d deve ter exatamente um 'P'.\n", fase);
        Liberar_Partida(&nova);
        return false;
    }

    inicializarPlayer(&nova.entregador, nova.mapa);
    if (!Criar_Kits(&nova.kits, nova.totalKits, nova.mapa) ||
        !Criar_Zumbis(&nova.zumbis, nova.totalZumbis, nova.mapa)) {
        fprintf(stderr, "Erro: memória insuficiente para a fase %d.\n", fase);
        Liberar_Partida(&nova);
        return false;
    }

    nova.entregador.vidas = preservarProgresso ? partida->entregador.vidas : VIDAS_INICIAIS;
    nova.pontos = preservarProgresso ? partida->pontos : 0;
    nova.pontosEntrada = nova.pontos;
    nova.pilha.topo = -1;
    nova.kitsPendentes = nova.totalKits;
    nova.fase = fase;
    nova.tempoRestante = (float)nova.mapa->tempoLimiteSegundos;
    nova.tempoCiclo = 0.0f;
    nova.status = PARTIDA_EM_ANDAMENTO;

    Liberar_Partida(partida);
    *partida = nova;
    return true;
}

bool Portoes_Abertos(const Partida *partida) {
    return partida->tempoCiclo < TEMPO_PORTAO_ABERTO;
}

float Tempo_Restante_Portoes(const Partida *partida) {
    return (Portoes_Abertos(partida) ? TEMPO_PORTAO_ABERTO : CICLO_PORTOES) - partida->tempoCiclo;
}

void Atualizar_Partida(Partida *partida, Comandos comandos, float deltaTime) {
    if (!partida->mapa || partida->status != PARTIDA_EM_ANDAMENTO) {
        return;
    }

    // Os relogios so avancam aqui: com o menu aberto nada e descontado
    partida->tempoCiclo = fmodf(partida->tempoCiclo + deltaTime, CICLO_PORTOES);
    partida->tempoRestante -= deltaTime;
    if (partida->tempoRestante <= 0.0f) {
        partida->tempoRestante = 0.0f;
        partida->status = PARTIDA_DERROTA;
        return;
    }

    const bool portoesAbertos = Portoes_Abertos(partida);
    atualizarMovimentoPlayer(&partida->entregador, &partida->pilha, partida->mapa,
                             comandos, portoesAbertos, deltaTime);
    atualizarZumbis(partida->zumbis, partida->totalZumbis, partida->mapa,
                    portoesAbertos, partida->entregador.pos_atual, deltaTime);

    if (verificarColisaoZumbis(&partida->entregador, &partida->pilha, &partida->pontos,
                               partida->kits, partida->zumbis, partida->totalZumbis)) {
        partida->status = PARTIDA_DERROTA;
        return;
    }

    if (comandos.interagir) {
        interagirComMapa(&partida->entregador, &partida->pilha, partida->mapa, partida->kits,
                         partida->totalKits, &partida->pontos, &partida->kitsPendentes);
    }

    partida->bloqueadoNaSaida = false;
    const Posicao pos = partida->entregador.pos_atual;
    if (partida->mapa->celulas[pos.linha][pos.coluna] == 'S') {
        if (partida->kitsPendentes <= 0 && partida->pilha.topo < 0) {
            partida->pontos += 100;
            partida->status = (partida->fase < TOTAL_FASES) ? PARTIDA_FASE_CONCLUIDA
                                                           : PARTIDA_VITORIA;
        } else {
            partida->bloqueadoNaSaida = true;
        }
    }
}

void Liberar_Partida(Partida *partida) {
    if (!partida) {
        return;
    }
    Liberar_Mapa(partida->mapa);
    Liberar_Kits(partida->kits);
    Liberar_Zumbis(partida->zumbis);
    *partida = (Partida){0};
}
