#ifndef SALVAMENTO_H
#define SALVAMENTO_H

#include <stdio.h>
#include "partida.h"

#define ARQUIVO_SALVAMENTO "save.bin"
#define ASSINATURA_SALVAMENTO "ZSAV" // 4 bytes no inicio do arquivo
#define VERSAO_SALVAMENTO 1

typedef enum {
    SALVAMENTO_OK,
    SALVAMENTO_ERRO_ABRIR,
    SALVAMENTO_ERRO_GRAVAR,
    SALVAMENTO_ERRO_LER,      // arquivo incompleto
    SALVAMENTO_ERRO_FORMATO,  // assinatura ou versao desconhecida
    SALVAMENTO_ERRO_DADOS,    // valores inconsistentes
    SALVAMENTO_ERRO_MEMORIA
} ResultadoSalvamento;

// Grava o estado da partida em arquivo binario (o save anterior so e trocado se der certo)
ResultadoSalvamento Salvar_Partida(const Partida *partida, const char *arquivo);

// Le, valida e substitui a partida atual. Em caso de erro, ela fica intacta.
ResultadoSalvamento Carregar_Partida(Partida *partida, const char *arquivo);

// Le a assinatura, a versao e os dados para uma partida temporaria (alocando os vetores)
ResultadoSalvamento Reconstruir_Partida(Partida *destino, FILE *arquivo);

// Verifica se os dados reconstruidos sao coerentes
bool Validar_Salvamento(const Partida *partida);

// Libera a partida que sera substituida
void Liberar_Estado_Anterior(Partida *partida);

const char *Mensagem_Salvamento(ResultadoSalvamento resultado);

#endif // SALVAMENTO_H
