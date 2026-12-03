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

static void atualizarGameplay(Menu *menu, Partida *partida, float deltaTime) {
    const int atalho = lerAtalhoDeFase();
    if (atalho != 0 && Iniciar_Fase(partida, atalho, false)) {
        Trocar_Tela(menu, GAMEPLAY);
        return;
    }

    if (partida->status == PARTIDA_FASE_CONCLUIDA) {
        if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) &&
            Iniciar_Fase(partida, partida->fase + 1, true)) {
            Trocar_Tela(menu, GAMEPLAY);
        }
        return;
    }

    if (IsKeyPressed(KEY_TAB)) {
        Abrir_Menu(menu);
        return;
    }

    Atualizar_Partida(partida, Ler_Comandos(menu), deltaTime);

    if (partida->status == PARTIDA_VITORIA) {
        Trocar_Tela(menu, VITORIA);
    } else if (partida->status == PARTIDA_DERROTA) {
        Trocar_Tela(menu, FIM_DE_JOGO);
    }
}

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