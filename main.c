// Loop principal e integracao entre os modulos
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
        if (menu.tela != GAMEPLAY) {
            Desenhar_Menu(&menu, &partida);
        }
        EndDrawing();
    }

    Liberar_Partida(&partida);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
