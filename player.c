#include "player.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Tempo de espera entre passos conforme a carga
float obterIntervaloPasso(int quantidadeKits) {
    switch (quantidadeKits) {
        case 0: return 0.25f; // Vazio: 4 blocos/s
        case 1: return 0.33f; // 1 kit: ~3 blocos/s
        case 2: return 0.50f; // 2 kits: 2 blocos/s
        case 3: return 1.00f; // 3 kits (cheio): 1 bloco/s
        default: return 0.25f;
    }
}

void inicializarPlayer(Entregador *player, Mapa *mapa) {
    player->vidas = 3;
    player->tempo_acumulado = 0.0f;
    strcpy(player->mensagem_status, "Use WASD ou Setas para andar");

    for (int i = 0; i < mapa->linhas; i++) {
        for (int j = 0; j < mapa->colunas; j++) {
            if (mapa->celulas[i][j] == 'P') {
                player->pos_inicial = (Posicao){i, j};
                player->pos_atual = (Posicao){i, j};
                player->pos_anterior = (Posicao){i, j};
                // limpa o 'P' do terreno para não deixar rastro fixo
                mapa->celulas[i][j] = ' ';
            }
        }
    }
}

bool Criar_Kits(Kit **kits, int total, Mapa *mapa) {
    *kits = NULL;
    if (total <= 0) {
        return true;
    }

    *kits = malloc((size_t)total * sizeof(Kit));
    if (!*kits) {
        return false;
    }

    int idx = 0;
    for (int i = 0; i < mapa->linhas && idx < total; i++) {
        for (int j = 0; j < mapa->colunas && idx < total; j++) {
            const char c = mapa->celulas[i][j];
            if (c == 'a' || c == 'b' || c == 'c') {
                (*kits)[idx] = (Kit){idx, c, {i, j}, KIT_NO_CHAO};
                idx++;
                // a letra sai do terreno; o kit é desenhado pelo vetor dinâmico
                mapa->celulas[i][j] = ' ';
            }
        }
    }
    return true;
}

void Liberar_Kits(Kit *kits) {
    free(kits);
}

void atualizarMovimentoPlayer(Entregador *player, const PilhaKits *pilha, const Mapa *mapa,
                              Comandos comandos, bool portoesAbertos, float deltaTime) {
    // Acumula o tempo decorrido desde o último frame
    player->tempo_acumulado += deltaTime;

    // Descobre quantos kits estão na mochila (topo + 1) para calcular a velocidade
    int qtdKits = pilha->topo + 1;
    float intervaloNecessario = obterIntervaloPasso(qtdKits);

    int dLinha = comandos.dLinha;
    int dColuna = comandos.dColuna;

    // O acumulador nunca passa do intervalo (mesmo empurrando uma parede),
    // para que o valor salvo em arquivo seja sempre limitado
    if (player->tempo_acumulado > intervaloNecessario) {
        player->tempo_acumulado = intervaloNecessario;
    }

    // Se nenhuma tecla de direção está pressionada, permite andar imediatamente no próximo toque
    if (dLinha == 0 && dColuna == 0) {
        return;
    }

    // Só efetua o passo se já passou o tempo necessário da carga atual
    if (player->tempo_acumulado >= intervaloNecessario) {
        int novaLinha = player->pos_atual.linha + dLinha;
        int novaColuna = player->pos_atual.coluna + dColuna;

        // 1. Checa limites do mapa
        if (novaLinha < 0 || novaLinha >= MAPA_LINHAS || novaColuna < 0 || novaColuna >= MAPA_COLUNAS) {
            return;
        }

        char celulaDestino = mapa->celulas[novaLinha][novaColuna];

        // 2. Checa colisão com parede '#'
        if (celulaDestino == '#') {
            return;
        }

        // 3. Checa colisão com portão 'D' fechado
        // (Nota: se o jogador já estiver EM CIMA do portão que fechou, ele consegue sair para uma célula livre)
        if (celulaDestino == 'D' && !portoesAbertos) {
            strcpy(player->mensagem_status, "Portao fechado!");
            return;
        }

        // 4. Movimento válido! Atualiza posição anterior e atual
        player->pos_anterior = player->pos_atual;
        player->pos_atual.linha = novaLinha;
        player->pos_atual.coluna = novaColuna;

        // Consome o tempo do passo
        player->tempo_acumulado = 0.0f;
    }
}

void interagirComMapa(Entregador *player, PilhaKits *pilha, const Mapa *mapa, Kit *kits,
                      int totalKits, int *pontos, int *kitsPendentes) {
    int lin = player->pos_atual.linha;
    int col = player->pos_atual.coluna;

    // --- CASO 1: Verificar se existe um kit NO CHÃO na célula atual ---
    for (int i = 0; i < totalKits; i++) {
        if (kits[i].estado == KIT_NO_CHAO &&
            kits[i].pos_original.linha == lin &&
            kits[i].pos_original.coluna == col) {

            // Verifica se a pilha ainda tem espaço (máximo 3: índices 0, 1, 2)
            if (pilha->topo < CAPACIDADE_PILHA - 1) {
                pilha->topo++;
                pilha->ids[pilha->topo] = kits[i].id; // Push na pilha!
                kits[i].estado = KIT_TRANSPORTADO;
                strcpy(player->mensagem_status, TextFormat("Kit '%c' coletado!", kits[i].tipo));
            } else {
                strcpy(player->mensagem_status, "Carga cheia (3/3)!");
            }
            return; // Já interagiu nesta tecla
        }
    }

    // --- CASO 2: Verificar se o jogador está sobre um ABRIGO ('A', 'B' ou 'C') ---
    char celulaAtual = mapa->celulas[lin][col];
    if (celulaAtual == 'A' || celulaAtual == 'B' || celulaAtual == 'C') {
        if (pilha->topo == -1) {
            strcpy(player->mensagem_status, "Mochila vazia!");
            return;
        }

        // Olha apenas o kit no TOPO da pilha
        int idKitTopo = pilha->ids[pilha->topo];
        char tipoEsperado = (char)tolower(celulaAtual); // 'A' -> 'a', 'B' -> 'b', 'C' -> 'c'

        if (kits[idKitTopo].tipo == tipoEsperado) {
            // Entrega correta! Faz Pop da pilha
            pilha->topo--;
            kits[idKitTopo].estado = KIT_ENTREGUE;
            *pontos += 100;
            if (*kitsPendentes > 0) {
                (*kitsPendentes)--;
            }
            strcpy(player->mensagem_status, TextFormat("Kit '%c' entregue! +100 pts", tipoEsperado));
        } else {
            // Tipo diferente do topo: não perde vida nem pontos
            strcpy(player->mensagem_status, TextFormat("Topo eh '%c', abrigo pede '%c'", kits[idKitTopo].tipo, tipoEsperado));
        }
    }
}

void resetarPlayerAposDano(Entregador *player, PilhaKits *pilha, Kit *kits) {
    // Volta para posição inicial
    player->pos_atual = player->pos_inicial;
    player->pos_anterior = player->pos_inicial;
    player->tempo_acumulado = 0.0f;

    // Esvazia a pilha devolvendo os kits transportados para suas posições originais no chão
    while (pilha->topo >= 0) {
        int idKit = pilha->ids[pilha->topo];
        kits[idKit].estado = KIT_NO_CHAO;
        pilha->topo--;
    }
    strcpy(player->mensagem_status, "Atingido! Kits devolvidos.");
}

void desenharPlayerEKits(const Entregador *player, const Kit *kits, int totalKits, int tileSize, int originX, int originY) {
    // 1. Desenha todos os kits que ainda estão no chão
    for (int i = 0; i < totalKits; i++) {
        if (kits[i].estado == KIT_NO_CHAO) {
            int x = originX + kits[i].pos_original.coluna * tileSize;
            int y = originY + kits[i].pos_original.linha * tileSize;

            Color corKit = WHITE;
            if (kits[i].tipo == 'a') corKit = (Color){105, 190, 211, 255};
            else if (kits[i].tipo == 'b') corKit = (Color){242, 165, 55, 255};
            else if (kits[i].tipo == 'c') corKit = (Color){188, 151, 213, 255};

            DrawRectangle(x + 2, y + 2, tileSize - 4, tileSize - 4, corKit);
            DrawText(TextFormat("%c", kits[i].tipo), x + 6, y + 4, 12, BLACK);
        }
    }

    // 2. Desenha o Entregador (Player) por cima do mapa e dos kits
    int px = originX + player->pos_atual.coluna * tileSize;
    int py = originY + player->pos_atual.linha * tileSize;

    DrawRectangle(px + 2, py + 2, tileSize - 4, tileSize - 4, YELLOW);
    DrawRectangleLines(px + 2, py + 2, tileSize - 4, tileSize - 4, ORANGE);
    DrawText("P", px + 6, py + 4, 12, BLACK);
}
