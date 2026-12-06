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

##Thayan
### 5. Arquitetura Modular, Menu/Pausa e Salvamento (`partida`, `menu`, `salvamento`, `desenho` e `main.c`)
- Centralização do estado da partida na estrutura `Partida` (`partida.h` / `partida.c`), reunindo `Mapa`, `Entregador`, vetores dinâmicos de `Zumbi` e `Kit`, pilha LIFO (`PilhaKits`), pontuação, fase, tempo restante, ciclo dos portões e status da partida, com alocação segura em estrutura temporária antes de substituir o estado atual.
- Alocação dinâmica da matriz do mapa (`Criar_Mapa` / `Liberar_Mapa`), leitura do tempo limite em segundos na primeira linha de cada arquivo `.txt` e validação de quantidade de entregadores (`'P'`) antes de iniciar a fase.
- Separação entre leitura de comandos (`Ler_Comandos`), lógica da partida (`Atualizar_Partida`), telas/menu (`menu.h` / `menu.c`) e renderização (`desenho.h` / `desenho.c`), mantendo `main.c` focado na integração dos módulos.
- Pausa real da simulação ao abrir o menu (`TAB`), utilizando tempo acumulado/restante para que os cronômetros e o ciclo dos portões não avancem durante a pausa, além de descarte de teclas após transições de tela e opções de novo jogo (`N`), carregar (`C`), salvar (`S` no menu de pausa), voltar (`V` na pausa) e sair (`Q`).
- Persistência em arquivo binário (`save.bin`) via `salvamento.h` / `salvamento.c` com escrita campo a campo, assinatura (`ZSAV`) e versão, gravação segura via arquivo temporário (`.tmp` / `.bak`), reconstrução em partida temporária e validação completa dos dados antes de aplicar.

## Em Desenvolvimento / Próximos Passos

