#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include "partida.h"

typedef enum GameScreen {
    INICIAL,
    MENU,
    DESCRICAO,
    PLAYER,
    DIFICULDADE,
    SELECAO,
    SALVAR,
    CARREGAR,
    GAMEPLAY,
    FIM_DE_JOGO,
    REGRAS,
    PAUSA,
    VITORIA
} GameScreen;

typedef struct {
    GameScreen tela;
    bool sair;                  // pede o encerramento do programa
    bool aguardandoSoltarTeclas; // descarta comandos usados numa transicao
    char mensagem[96];          // resultado de salvar/carregar ou erro
} Menu;

// Exibe as opcoes do contexto atual (inicial, pausa, vitoria ou derrota)
void Desenhar_Menu(const Menu *menu, const Partida *partida);

// Le as teclas e executa a acao escolhida
void Atualizar_Menu(Menu *menu, Partida *partida);

// Entra no menu de pausa (a simulacao deixa de ser atualizada)
void Abrir_Menu(Menu *menu);

// Volta a partida
void Fechar_Menu(Menu *menu);

// Inicia uma nova partida em mapa1.txt
void Novo_Jogo(Menu *menu, Partida *partida);

// Encerra o programa sem salvar automaticamente
void Sair_Jogo(Menu *menu);

// Troca de tela limpando a mensagem e descartando as teclas em uso
void Trocar_Tela(Menu *menu, GameScreen tela);

// Le os comandos de jogo (WASD/setas e ESPACO), respeitando o descarte apos transicoes
Comandos Ler_Comandos(Menu *menu);

#endif // MENU_H
