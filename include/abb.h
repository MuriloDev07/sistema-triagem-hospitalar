#ifndef ABB_H
#define ABB_H

#include "atendimento.h"

typedef struct NoABB {
    Atendimento atendimento;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

// Função auxiliar: Cria o nó para ser utilizado na árvore
NoABB* abb_criar_no (Atendimento atendimento);

// Insere o nó criado na árvore
NoABB* abb_inserir (NoABB *raiz, Atendimento atendimento);

// Busca um nó usando o id
const NoABB* abb_buscar (const NoABB *raiz, int id);

// Lista todos os nós em ordem
void abb_listar_em_ordem (const NoABB *raiz);

NoABB* abb_remover(NoABB *raiz, int id_atendimento);

typedef void (*CallbackAtendimento)(const Atendimento *atendimento, void *contexto);

void abb_percorrer_pre_ordem(const NoABB *raiz, CallbackAtendimento callback, void *contexto);

// Libera todos os nós da árvore em Pós-Ordem
void abb_liberar(NoABB *raiz);

#endif