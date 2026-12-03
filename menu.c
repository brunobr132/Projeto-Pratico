#include "menu.h"
#include "desenho.h"
#include "salvamento.h"
#include "raylib.h"
#include <stdio.h>

void Trocar_Tela(Menu *menu, GameScreen tela) {
    menu->tela = tela;
    menu->mensagem[0] = '\0';
    menu->aguardandoSoltarTeclas = true;
}

void Abrir_Menu(Menu *menu) {
    Trocar_Tela(menu, PAUSA);
}

void Fechar_Menu(Menu *menu) {
    Trocar_Tela(menu, GAMEPLAY);
}

void Novo_Jogo(Menu *menu, Partida *partida) {
    if (Iniciar_Fase(partida, 1, false)) {
        Trocar_Tela(menu, GAMEPLAY);
    } else {
        snprintf(menu->mensagem, sizeof(menu->mensagem), "Erro ao carregar mapa1.txt.");
    }
}

void Sair_Jogo(Menu *menu) {
    menu->sair = true;
}

static void salvar(Menu *menu, const Partida *partida) {
    const ResultadoSalvamento r = Salvar_Partida(partida, ARQUIVO_SALVAMENTO);
    snprintf(menu->mensagem, sizeof(menu->mensagem), "%s",
             r == SALVAMENTO_OK ? "Partida salva." : Mensagem_Salvamento(r));
}

static void carregar(Menu *menu, Partida *partida) {
    const ResultadoSalvamento r = Carregar_Partida(partida, ARQUIVO_SALVAMENTO);
    if (r == SALVAMENTO_OK) {
        // Permanece no menu (agora com partida ativa) ate o jogador pressionar V
        Abrir_Menu(menu);
        snprintf(menu->mensagem, sizeof(menu->mensagem),
                 "Partida carregada. Pressione V para continuar.");
    } else {
        snprintf(menu->mensagem, sizeof(menu->mensagem), "%s", Mensagem_Salvamento(r));
    }
}

void Atualizar_Menu(Menu *menu, Partida *partida) {
    if (menu->tela == INICIAL) {
        Trocar_Tela(menu, MENU);
        return;
    }

    if (menu->tela == PAUSA) {
        if (IsKeyPressed(KEY_V)) {
            Fechar_Menu(menu);
        } else if (IsKeyPressed(KEY_S)) {
            salvar(menu, partida); // S so salva com o menu aberto
        } else if (IsKeyPressed(KEY_Q)) {
            Sair_Jogo(menu);
        }
        return;
    }

    // MENU, VITORIA e FIM_DE_JOGO oferecem as opcoes iniciais
    if (IsKeyPressed(KEY_N)) {
        Novo_Jogo(menu, partida);
    } else if (IsKeyPressed(KEY_C)) {
        carregar(menu, partida);
    } else if (IsKeyPressed(KEY_Q)) {
        Sair_Jogo(menu);
    }
}

static void textoCentralizado(const char *texto, int y, int tamanho, Color cor) {
    DrawText(texto, (SCREEN_WIDTH - MeasureText(texto, tamanho)) / 2, y, tamanho, cor);
}

void Desenhar_Menu(const Menu *menu, const Partida *partida) {
    const char *titulo = "RESIDENT EVIL";
    const char *opcoes = "N - Novo jogo     C - Carregar     Q - Sair";
    Color corTitulo = RED;

    if (menu->tela == PAUSA) {
        titulo = "JOGO PAUSADO";
        opcoes = "S - Salvar     Q - Sair     V - Voltar";
        corTitulo = RAYWHITE;
    } else if (menu->tela == VITORIA) {
        titulo = "TODAS AS FASES CONCLUIDAS!";
        corTitulo = GOLD;
    } else if (menu->tela == FIM_DE_JOGO) {
        titulo = (partida->tempoRestante <= 0.0f) ? "GAME OVER - Tempo esgotado!"
                                                  : "GAME OVER - Sem vidas!";
    }

    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 200});
    textoCentralizado(titulo, SCREEN_HEIGHT / 2 - 80, 30, corTitulo);
    if (menu->tela == VITORIA || menu->tela == FIM_DE_JOGO) {
        textoCentralizado(TextFormat("Pontuacao final: %06d", partida->pontos),
                          SCREEN_HEIGHT / 2 - 35, 18, RAYWHITE);
    }
    textoCentralizado(opcoes, SCREEN_HEIGHT / 2, 20, RAYWHITE);
    textoCentralizado(menu->mensagem, SCREEN_HEIGHT / 2 + 45, 16, YELLOW);
}

Comandos Ler_Comandos(Menu *menu) {
    Comandos comandos = {0, 0, false};
    const bool cima = IsKeyDown(KEY_UP) || IsKeyDown(KEY_W);
    const bool baixo = IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S);
    const bool esquerda = IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A);
    const bool direita = IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D);

    // Depois de uma transicao, ignora tudo ate as teclas de jogo serem soltas
    if (menu->aguardandoSoltarTeclas) {
        if (cima || baixo || esquerda || direita ||
            IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_ENTER)) {
            return comandos;
        }
        menu->aguardandoSoltarTeclas = false;
    }

    // Sem diagonal. Prioridade: Cima > Baixo > Esquerda > Direita
    if (cima) {
        comandos.dLinha = -1;
    } else if (baixo) {
        comandos.dLinha = 1;
    } else if (esquerda) {
        comandos.dColuna = -1;
    } else if (direita) {
        comandos.dColuna = 1;
    }
    comandos.interagir = IsKeyPressed(KEY_SPACE);
    return comandos;
}
