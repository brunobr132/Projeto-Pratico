#include "desenho.h"
#include "raylib.h"
#include <stdio.h>

static void desenharMapa(const Mapa *mapa, bool portoesAbertos) {
    const Color fundo = {225, 229, 231, 255};
    const Color parede = {48, 69, 90, 255};
    const Color borda = {36, 55, 75, 255};
    const Color gradeFundo = {207, 213, 216, 255};
    const Color gradeParede = {59, 79, 99, 255};
    const int larguraMapa = MAPA_COLUNAS * TILE;
    const int alturaMapa = MAPA_LINHAS * TILE;

    DrawRectangle(MAP_ORIGIN_X - TILE, MAP_ORIGIN_Y - TILE,
                  larguraMapa + 2 * TILE, alturaMapa + 2 * TILE, borda);

    for (int i = 0; i < MAPA_LINHAS; i++) {
        for (int j = 0; j < MAPA_COLUNAS; j++) {
            const int x = MAP_ORIGIN_X + j * TILE;
            const int y = MAP_ORIGIN_Y + i * TILE;
            const bool paredeCelula = mapa->celulas[i][j] == '#';

            DrawRectangle(x, y, TILE, TILE, paredeCelula ? parede : fundo);
            DrawRectangleLines(x, y, TILE, TILE,
                               paredeCelula ? gradeParede : gradeFundo);
        }
    }

    for (int i = 0; i < MAPA_LINHAS; i++) {
        for (int j = 0; j < MAPA_COLUNAS; j++) {
            const int x = MAP_ORIGIN_X + j * TILE;
            const int y = MAP_ORIGIN_Y + i * TILE;
            const char celula = mapa->celulas[i][j];
            Color corMarcador;

            switch (celula) {
                case 'P':
                    corMarcador = YELLOW;
                    break;
                case 'Z':
                    DrawCircle(x + TILE / 2, y + TILE / 2, TILE / 2 - 2, LIME);
                    DrawText("Z", x + 5, y + 2, 10, BLACK);
                    continue;
                case 'a':
                    corMarcador = (Color){105, 190, 211, 255};
                    break;
                case 'b':
                case 'B':
                    corMarcador = (Color){242, 165, 55, 255};
                    break;
                case 'c':
                    corMarcador = (Color){188, 151, 213, 255};
                    break;
                case 'C':
                    corMarcador = (Color){171, 126, 201, 255};
                    break;
                case 'D':
                    corMarcador = portoesAbertos
                        ? (Color){70, 190, 90, 255}
                        : (Color){255, 0, 0, 255};
                    break;
                case 'A':
                    corMarcador = (Color){112, 199, 186, 255};
                    break;
                case 'S':
                    corMarcador = (Color){181, 184, 186, 255};
                    break;
                default:
                    continue;
            }

            DrawRectangle(x + 2, y + 2, TILE - 4, TILE - 4, corMarcador);
            DrawText(TextFormat("%c", celula), x + 4, y + 2, 10, BLACK);
        }
    }
}

static void desenharHUD(
    int vidas, int pontos, int fase,
    int kitsPendentes, const char *carga, int cargaAtual, int capacidade,
    int portoesAbertos, int totalPortoes,
    int minutos, int segundos
) {
    const int largura = GetScreenWidth();
    const int y = GetScreenHeight() - HUD_HEIGHT;
    const Color fundo = {24, 40, 52, 255};
    const Color textoSecundario = {175, 190, 198, 255};

    DrawRectangle(0, y, largura, HUD_HEIGHT, fundo);

    DrawText(TextFormat("VIDAS %d", vidas), 4, y + 4, 11, RAYWHITE);
    DrawText(TextFormat("PONTOS %06d", pontos),
             (int)(largura * 0.10f), y + 4, 11, RAYWHITE);
    DrawText(TextFormat("FASE %d", fase),
             (int)(largura * 0.265f), y + 4, 11, RAYWHITE);
    DrawText(TextFormat("TEMPO %02d:%02d", minutos, segundos),
             (int)(largura * 0.35f), y + 4, 11, RAYWHITE);
    DrawText(TextFormat("KITS PENDENTES %d", kitsPendentes),
             (int)(largura * 0.49f), y + 4, 11, RAYWHITE);

    DrawText(TextFormat("CARGA: %s (%d/%d)", carga, cargaAtual, capacidade),
             4, y + 28, 9, textoSecundario);
    DrawText(TextFormat("PORTÕES: abertos %d/%d",
                        portoesAbertos, totalPortoes),
             (int)(largura * 0.17f), y + 28, 9, textoSecundario);
    DrawText("TAB: menu", (int)(largura * 0.39f), y + 28, 9, textoSecundario);
    DrawText("ESPAÇO: coletar / entregar",
             (int)(largura * 0.49f), y + 28, 9, textoSecundario);
}

static int contarPortoes(const Mapa *mapa) {
    int total = 0;
    for (int i = 0; i < mapa->linhas; i++) {
        for (int j = 0; j < mapa->colunas; j++) {
            total += mapa->celulas[i][j] == 'D';
        }
    }
    return total;
}

void Desenhar_Partida(const Partida *partida) {
    const bool portoesAbertos = Portoes_Abertos(partida);

    desenharMapa(partida->mapa, portoesAbertos);
    desenharPlayerEKits(&partida->entregador, partida->kits, partida->totalKits,
                        TILE, MAP_ORIGIN_X, MAP_ORIGIN_Y);
    desenharZumbis(partida->zumbis, partida->totalZumbis, TILE, MAP_ORIGIN_X, MAP_ORIGIN_Y);

    if (partida->bloqueadoNaSaida && partida->status == PARTIDA_EM_ANDAMENTO) {
        DrawText("Entregue todos os kits antes de sair por S!",
                 MAP_ORIGIN_X + 10, MAP_ORIGIN_Y + 10, 16, YELLOW);
    }

    if (partida->status == PARTIDA_FASE_CONCLUIDA) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 175});
        DrawText(TextFormat("FASE %d CONCLUIDA!", partida->fase),
                 SCREEN_WIDTH / 2 - 135, SCREEN_HEIGHT / 2 - 30, 26, GREEN);
        DrawText("Pressione ENTER ou ESPACO para a proxima fase",
                 SCREEN_WIDTH / 2 - 210, SCREEN_HEIGHT / 2 + 10, 16, RAYWHITE);
    }

    char textoCarga[20] = "vazia";
    if (partida->pilha.topo >= 0) {
        const int idTopo = partida->pilha.ids[partida->pilha.topo];
        snprintf(textoCarga, sizeof(textoCarga), "topo: %c", partida->kits[idTopo].tipo);
    }

    const int totalPortoes = contarPortoes(partida->mapa);
    desenharHUD(partida->entregador.vidas, partida->pontos, partida->fase,
                partida->kitsPendentes, textoCarga,
                partida->pilha.topo + 1, CAPACIDADE_PILHA,
                portoesAbertos ? totalPortoes : 0, totalPortoes,
                (int)partida->tempoRestante / 60, (int)partida->tempoRestante % 60);

    DrawText(TextFormat("PORTAO D: %s (%.1fs)",
                        portoesAbertos ? "ABERTO" : "FECHADO",
                        Tempo_Restante_Portoes(partida)),
             10, GetScreenHeight() - HUD_HEIGHT - 20, 12,
             portoesAbertos ? GREEN : RED);
}
