#ifndef PILHA_H
#define PILHA_H

#include "atendimento.h"

typedef enum {OP_ABRIR_ATENDIMENTO, OP_CHAMAR_PROXIMO, OP_FINALIZAR_ATENDIMENTO} TipoOperacao;

typedef struct NoHistorico {
    TipoOperacao operacao;
    Atendimento dados;
    struct NoHistorico *proximo;
} NoHistorico;

typedef struct {
    NoHistorico *topo;
    int tamanho;
} PilhaHistorico;

void pilha_inicializar(PilhaHistorico *pilha);
int pilha_vazia(const PilhaHistorico *pilha);
int pilha_empilhar(PilhaHistorico *pilha, TipoOperacao operacao, Atendimento dados);
int pilha_desempilhar(PilhaHistorico *pilha, TipoOperacao *operacao_destino, Atendimento *dados_destino);
void pilha_liberar(PilhaHistorico *pilha);

#endif