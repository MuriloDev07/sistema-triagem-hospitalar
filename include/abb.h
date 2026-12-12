#ifndef ABB_H
#define ABB_H

#include "paciente.h"

typedef struct NoABB {
    Paciente paciente;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

// Função auxiliar: Cria o nó para ser utilizado na árvore
NoABB* abb_criar_no (Paciente paciente);

// Insere o nó criado na árvore
NoABB* abb_inserir (NoABB *raiz, Paciente paciente);

// Busca um nó usando o id
const NoABB* abb_buscar (const NoABB *raiz, int id);

// Lista todos os nós em ordem
void abb_listar_em_ordem (const NoABB *raiz);

// Libera todos os nós da árvore em Pós-Ordem
void abb_liberar(NoABB *raiz);

#endif