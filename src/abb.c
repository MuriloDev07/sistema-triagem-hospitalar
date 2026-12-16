#include <stdlib.h>
#include "../include/abb.h"
#include "../include/atendimento.h"


NoABB* abb_criar_no (Atendimento atendimento) {
    NoABB *novo = malloc(sizeof(NoABB));
    if (novo != NULL) {
        novo->atendimento = atendimento;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

NoABB* abb_inserir (NoABB *raiz, Atendimento atendimento) {
    if (raiz == NULL) {
        return abb_criar_no(atendimento);
    }

    if (atendimento.id_atendimento < raiz->atendimento.id_atendimento) {
        raiz->esq = abb_inserir(raiz->esq, atendimento);
    } else if (atendimento.id_atendimento > raiz->atendimento.id_atendimento) {
        raiz->dir = abb_inserir(raiz->dir, atendimento);
    }
    
    return raiz;
}

const NoABB* abb_buscar (const NoABB *raiz, int id_atendimento) {
    if (raiz == NULL || raiz->atendimento.id_atendimento == id_atendimento) {
        return raiz; 
    }

    if (id_atendimento < raiz->atendimento.id_atendimento) {
        return abb_buscar(raiz->esq, id_atendimento);
    } 
    
    return abb_buscar(raiz->dir, id_atendimento);
}

void abb_listar_em_ordem (const NoABB *raiz) {
    if (raiz != NULL) {
        abb_listar_em_ordem(raiz->esq);
        atendimento_exibir_resumo(&raiz->atendimento);
        abb_listar_em_ordem(raiz->dir);
    }
}

// Função auxiliar interna para achar o menor nó de uma subárvore
static NoABB* abb_encontrar_minimo(NoABB *raiz) {
    NoABB *atual = raiz;
    while (atual != NULL && atual->esq != NULL) {
        atual = atual->esq;
    }
    return atual;
}

NoABB* abb_remover(NoABB *raiz, int id_atendimento) {
    if (raiz == NULL) return NULL;
    
    // 1. Navega até encontrar o nó alvo
    if (id_atendimento < raiz->atendimento.id_atendimento) {
        raiz->esq = abb_remover(raiz->esq, id_atendimento);
    } else if (id_atendimento > raiz->atendimento.id_atendimento) {
        raiz->dir = abb_remover(raiz->dir, id_atendimento);
    } else {
        // Caso 1 e Caso 2: sem filho à esquerda ou sem filho à direita (inclui nó folha)
        if (raiz->esq == NULL || raiz->dir == NULL) {
            NoABB *temp = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return temp;
        }
    
        // Caso 3: dois filhos -> substitui pelo menor da subárvore direita
        NoABB *sucessor = abb_encontrar_minimo(raiz->dir);
        raiz->atendimento = sucessor->atendimento;
        raiz->dir = abb_remover(raiz->dir, sucessor->atendimento.id_atendimento);
    }

    return raiz;
}

void abb_percorrer_pre_ordem(const NoABB *raiz, CallbackAtendimento callback, void *contexto) {
    if (raiz == NULL || callback == NULL) return;

    // Pré-Ordem: primeiro processa a raiz atual chamando o ponteiro de função
    callback(&raiz->atendimento, contexto);

    // Depois percorre recursivamente para esquerda e direita repassando callback e contexto
    abb_percorrer_pre_ordem(raiz->esq, callback, contexto);
    abb_percorrer_pre_ordem(raiz->dir, callback, contexto);
}

void abb_liberar (NoABB *raiz) {
    if (raiz != NULL) {
        abb_liberar(raiz->esq); // A função para aqui e liberar toda a subarvore esq
        abb_liberar(raiz->dir); // A função retoma e libera toda a subarvore dir
        free(raiz); // Por fim ela libera a raiz depois que os dois lados foram liberados
    }
}