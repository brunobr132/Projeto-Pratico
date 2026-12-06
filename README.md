# Projeto-Pratico
# para compilar o arquivo 
"gcc main.c mapa.c player.c zumbi.c partida.c menu.c salvamento.c desenho.c -o jogo.exe -lraylib -lwinmm -lgdi32 -lopengl32"

# MAPA

 para trocar o mapa o  atalho e F1-F3 ou Ctrl+Shitf+1-3


## João:

## Funcionalidades Implementadas
Entregador, Pilha LIFO e Kits (`player.h`, `player.c`):
Movimentação discreta por célula (`WASD` ou setas) com intervalo de passo ajustado pela quantidade de kits carregados (até 3).
Coleta (`a`, `b`, `c`) e entrega nos abrigos correspondentes (`A`, `B`, `C`) usando a tecla `ESPAÇO` e pilha LIFO (apenas o kit do topo é avaliado na entrega).
Os kits transportados são devolvidos para o chão na posição inicial e reset do jogador ao sofrer dano.

Zumbis e Colisões (`zumbi.h`, `zumbi.c`):
Movimentação discreta a cada `0.5s` (`2 blocos/s`), respeitando paredes e portões fechados sem alterar os marcadores estáticos do terreno.
Patrulha aleatória fora do raio de aproximação, perseguição por distância de Manhattan dentro do raio definido e prevenção de sobreposição entre zumbis.
Detecção de colisão (mesma célula ou cruzamento), aplicando penalidade de vida/pontos e verificando condição de Game Over.

Reinicialização dinâmica de entidades entre fases/mapas (reiniciarEntidadesDoMapa e carregarFase): limpeza segura da memória alocada (liberarKits e liberarZumbis) e reconstrução automática do entregador, kits e zumbis ao carregar qualquer mapa (mapa1.txt, mapa2.txt, mapa3.txt), tanto na progressão normal quanto nos atalhos de teste (F1, F2, F3).

Preservação de progresso entre fases: manutenção da pontuação acumulada e das vidas restantes do jogador ao avançar de fase, com bônus de +100 pontos ao concluir cada etapa.

Validação da saída ('S'): verificação de que todos os kits do mapa foram entregues (kitsPendentes <= 0) e que a pilha LIFO está vazia (topo < 0) antes de liberar a saída, exibindo aviso na tela caso o jogador tente sair com entregas pendentes.

Integração com o cronômetro da fase e condições de derrota: encerramento da partida por tempo esgotado (00:00) ou por perda de todas as vidas, bloqueando a movimentação e exibindo o motivo específico no overlay de GAME OVER.

Telas de feedback de progressão: overlays visuais para Fase Concluída (avançando com ENTER ou ESPAÇO) e Todas as Fases Concluídas (exibindo a pontuação final).

Gerenciamento de estado sem variáveis globais mutáveis (main.c): o estado da partida (mapa, estado dos portões, ciclo de tempo e progressão de fase) passou a ser gerenciado localmente no main e repassado explicitamente às funções.

## Thayan
### Arquitetura Modular, Menu/Pausa e Salvamento (`partida`, `menu`, `salvamento`, `desenho` e `main.c`)
- Centralização do estado da partida na estrutura `Partida` (`partida.h` / `partida.c`), reunindo `Mapa`, `Entregador`, vetores dinâmicos de `Zumbi` e `Kit`, pilha LIFO (`PilhaKits`), pontuação, fase, tempo restante, ciclo dos portões e status da partida, com alocação segura em estrutura temporária antes de substituir o estado atual.
- Alocação dinâmica da matriz do mapa (`Criar_Mapa` / `Liberar_Mapa`), leitura do tempo limite em segundos na primeira linha de cada arquivo `.txt` e validação de quantidade de entregadores (`'P'`) antes de iniciar a fase.
- Separação entre leitura de comandos (`Ler_Comandos`), lógica da partida (`Atualizar_Partida`), telas/menu (`menu.h` / `menu.c`) e renderização (`desenho.h` / `desenho.c`), mantendo `main.c` focado na integração dos módulos.
- Pausa real da simulação ao abrir o menu (`TAB`), utilizando tempo acumulado/restante para que os cronômetros e o ciclo dos portões não avancem durante a pausa, além de descarte de teclas após transições de tela e opções de novo jogo (`N`), carregar (`C`), salvar (`S` no menu de pausa), voltar (`V` na pausa) e sair (`Q`).
- Persistência em arquivo binário (`save.bin`) via `salvamento.h` / `salvamento.c` com escrita campo a campo, assinatura (`ZSAV`) e versão, gravação segura via arquivo temporário (`.tmp` / `.bak`), reconstrução em partida temporária e validação completa dos dados antes de aplicar.

## Como Jogar e controles
Coletar todos os kits médicos espalhados pelo mapa (a, b, c) — capacidade máxima de 3 kits simultâneos na mochila (pilha LIFO).

Entregar cada kit no abrigo correspondente (A, B, C). Apenas o kit no topo da pilha pode ser entregue por vez (+100 pontos por entrega).

Evitar colisão com os zumbis (Z) e observar o ciclo dos portões (D, que alternam a cada 4.0s entre abertos e fechados).

Após entregar todos os kits e esvaziar a mochila, alcançar a saída (S) antes que o tempo acabe (+100 pontos de bônus de conclusão de fase).

## Velocidade por Carga
0 kits: 4 blocos/s (0,25s por passo)

1 kit: ~3 blocos/s (0,33s por passo)

2 kits: 2 blocos/s (0,50s por passo)

3 kits (cheio): 1 bloco/s (1,00s por passo)

## Teclas Durante a Partida (GAMEPLAY)
Movimentação: W, A, S, D ou Setas direcionais (sem movimento diagonal; prioridade de resolução quando múltiplas teclas são mantidas: Cima > Baixo > Esquerda > Direita).

Coletar / Entregar kit: ESPAÇO

Abrir menu de pausa: TAB (pausa toda a simulação sem descontar tempo)

Avançar para a próxima fase (após concluir a fase): ENTER ou ESPAÇO

Atalhos de teste de fase: F1, F2, F3 (ou Ctrl + Shift + 1/2/3)

## Teclas nos Menus
Menu Inicial / Vitória / Game Over:

N — Iniciar novo jogo (mapa1.txt)

C — Carregar partida salva (save.bin)

Q — Sair do jogo

Menu de Pausa (TAB):

S — Salvar partida atual em save.bin

V — Voltar para a partida

Q — Sair sem salvar automaticamente


## Organização dos Arquivos
main.c — Loop principal, inicialização da janela/áudio e integração entre telas, entrada de usuário e módulos.

mapa.h / mapa.c — Alocação dinâmica da matriz do mapa, leitura do tempo limite e das 20×40 células a partir dos arquivos .txt e contagem de entidades.

player.h / player.c — Estruturas Entregador, Kit, PilhaKits e Comandos; movimentação temporizada por carga, coleta/entrega LIFO e reset após dano.

zumbi.h / zumbi.c — Alocação dinâmica dos zumbis, movimentação discreta (0,5s), patrulha/perseguição por distância de Manhattan, prevenção de sobreposição e detecção de colisão (mesma célula e cruzamento).

partida.h / partida.c — Estrutura central Partida, carregamento seguro de fases, controle dos portões temporizados, regras de vitória/derrota e liberação de memória.

salvamento.h / salvamento.c — Serialização binária campo a campo (save.bin com cabeçalho ZSAV v1), gravação atômica via arquivo temporário (.tmp/.bak) e validação completa ao carregar.

menu.h / menu.c — Máquina de estados das telas (GameScreen), leitura e descarte de comandos nas transições e ações de novo jogo, pausa, salvar e carregar.

desenho.h / desenho.c — Renderização do mapa, entidades, avisos, telas de transição e HUD inferior.

mapa1.txt, mapa2.txt, mapa3.txt — Arquivos de definição das fases.

