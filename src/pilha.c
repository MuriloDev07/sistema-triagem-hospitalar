#include <stdlib.h>
#include "../include/pilha.h"

void pilha_inicializar(PilhaHistorico *pilha) {
    if (pilha == NULL) return;
    pilha->topo = NULL;
    pilha->tamanho = 0;
}

int pilha_vazia(const PilhaHistorico *pilha) {
    return (pilha == NULL || pilha->topo == NULL);
}

int pilha_empilhar(PilhaHistorico *pilha, TipoOperacao operacao, Atendimento dados) {
    if (pilha == NULL) return 0;

    NoHistorico *novo = (NoHistorico *)malloc(sizeof(NoHistorico));
    if (novo == NULL) return 0;

    novo->operacao = operacao;
    novo->dados = dados;
    novo->proximo = pilha->topo;

    pilha->topo = novo;
    pilha->tamanho++;
    return 1;
}

int pilha_desempilhar(PilhaHistorico *pilha, TipoOperacao *operacao_destino, Atendimento *dados_destino) {
    if (pilha_vazia(pilha)) return 0;

    NoHistorico *removido = pilha->topo;

    if (operacao_destino != NULL) {
        *operacao_destino = removido->operacao;
    }
    if (dados_destino != NULL) {
        *dados_destino = removido->dados;
    }

    pilha->topo = removido->proximo;
    free(removido);
    pilha->tamanho--;
    return 1;
}

void pilha_liberar(PilhaHistorico *pilha) {
    if (pilha == NULL) return;

    while (!pilha_vazia(pilha)) {
        pilha_desempilhar(pilha, NULL, NULL);
    }
}
