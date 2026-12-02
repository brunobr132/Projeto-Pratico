#include "raylib.h"
#include "desenho.h"
#include "menu.h"
#include "partida.h"

// Atalhos F1-F3 (ou Ctrl+Shift+1-3) para trocar de fase. Retorna 0 se nenhum foi usado.
static int lerAtalhoDeFase(void) {
    const bool ctrlShift = IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_LEFT_SHIFT);
    if (IsKeyPressed(KEY_F1) || (ctrlShift && IsKeyPressed(KEY_ONE))) return 1;
    if (IsKeyPressed(KEY_F2) || (ctrlShift && IsKeyPressed(KEY_TWO))) return 2;
    if (IsKeyPressed(KEY_F3) || (ctrlShift && IsKeyPressed(KEY_THREE))) return 3;
    return 0;
}

static float tempoRestantePortoes(float inicioCicloPortoes, bool portoesAbertos) {
    const float ciclo = TEMPO_PORTAO_ABERTO + TEMPO_PORTAO_FECHADO;
    const float tempoNoCiclo = fmodf((float)(GetTime() - inicioCicloPortoes), ciclo);

    if (portoesAbertos) {
        return TEMPO_PORTAO_ABERTO - tempoNoCiclo;
    }

    return ciclo - tempoNoCiclo;
}

void drawmapa(char mapa[HEIGHT][WIDTH], bool portoesAbertos) {
    const Color fundo = {225, 229, 231, 255};
    const Color parede = {48, 69, 90, 255};
    const Color borda = {36, 55, 75, 255};
    const Color gradeFundo = {207, 213, 216, 255};
    const Color gradeParede = {59, 79, 99, 255};
    const int larguraMapa = WIDTH * TILE;
    const int alturaMapa = HEIGHT * TILE;

    DrawRectangle(MAP_ORIGIN_X - TILE, MAP_ORIGIN_Y - TILE,
                  larguraMapa + 2 * TILE, alturaMapa + 2 * TILE, borda);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            const int x = MAP_ORIGIN_X + j * TILE;
            const int y = MAP_ORIGIN_Y + i * TILE;
            const bool paredeCelula = mapa[i][j] == '#';

            DrawRectangle(x, y, TILE, TILE, paredeCelula ? parede : fundo);
            DrawRectangleLines(x, y, TILE, TILE,
                               paredeCelula ? gradeParede : gradeFundo);
        }
    }

    if (IsKeyPressed(KEY_TAB)) {
        Abrir_Menu(menu);
        return;
    }

    *kitsPendentes = *totalKits;
    inicializarZumbis(zumbis, totalZumbis, mapa);

int main(void) {
    Menu menu = { .tela = INICIAL };
    Partida partida = {0};

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "RESIDENT EVIL");
    SetTargetFPS(60);
    InitAudioDevice();
    inicioCicloPortoes = (float)GetTime();
    SetRandomSeed((unsigned int)GetTime());

    while (!menu.sair && !WindowShouldClose()) {
        if (menu.tela == GAMEPLAY) {
            atualizarGameplay(&menu, &partida, GetFrameTime());
        } else {
            Atualizar_Menu(&menu, &partida);
        }

        BeginDrawing();
        ClearBackground(BLACK);
        if (partida.mapa) {
            Desenhar_Partida(&partida);
        }

        if (jogoConcluido) {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 185});
            DrawText(
                "TODAS AS FASES CONCLUIDAS!",
                SCREEN_WIDTH / 2 - 180,
                SCREEN_HEIGHT / 2 - 30,
                26,
                GOLD
            );
            DrawText(
                TextFormat("Pontuacao final: %06d | ESC para sair", player.pontos),
                SCREEN_WIDTH / 2 - 185,
                SCREEN_HEIGHT / 2 + 10,
                16,
                RAYWHITE
            );
        }

        int minutos = (int)tempoRestanteFase / 60;
        int segundos = (int)tempoRestanteFase % 60;

        desenharHUD(player.vidas, player.pontos, faseAtual, kitsPendentes, textoCarga,
                   player.topo + 1, 3, portoesAbertos ? 4 : 0, 4,
                   minutos, segundos);

        DrawText(
            TextFormat("PORTAO D: %s (%.1fs)",
                       portoesAbertos ? "ABERTO" : "FECHADO",
                       tempoRestantePortoes(inicioCicloPortoes, portoesAbertos)),
            10,
            GetScreenHeight() - HUD_HEIGHT - 20,
            12,
            portoesAbertos ? GREEN : RED
        );
        EndDrawing();
    }

    liberarKits(kits);
    liberarZumbis(zumbis);
    CloseWindow();
    return 0;
}