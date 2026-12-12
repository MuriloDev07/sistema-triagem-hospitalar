#include <stdlib.h>
#include "../include/abb.h"
#include "../include/paciente.h"

NoABB* abb_criar_no (Paciente paciente) {
    NoABB *novo = malloc(sizeof(NoABB));
    if (novo != NULL) {
        novo->paciente = paciente;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

NoABB* abb_inserir (NoABB *raiz, Paciente paciente) {
    if (raiz == NULL) {
        return abb_criar_no(paciente);
    }

    if (paciente.id < raiz->paciente.id) {
        raiz->esq = abb_inserir(raiz->esq, paciente);
    } else if (paciente.id > raiz->paciente.id) {
        raiz->dir = abb_inserir(raiz->dir, paciente);
    }

    return raiz;
}

const NoABB* abb_buscar (const NoABB *raiz, int id) {
    if (raiz == NULL || raiz->paciente.id == id) {
        return raiz; 
    }

    if (id < raiz->paciente.id) {
        return abb_buscar(raiz->esq, id);
    } 
    
    return abb_buscar(raiz->dir, id);
}

void abb_listar_em_ordem (const NoABB *raiz) {
    if (raiz != NULL) {
        abb_listar_em_ordem(raiz->esq);
        paciente_exibir_resumo(&raiz->paciente);
        abb_listar_em_ordem(raiz->dir);
    }
}

void abb_liberar (NoABB *raiz) {
    if (raiz != NULL) {
        abb_liberar(raiz->esq); // A função para aqui e liberar toda a subarvore esq
        abb_liberar(raiz->dir); // A função retoma e libera toda a subarvore dir
        free(raiz); // Por fim ela libera a raiz depois que os dois lados foram liberados
    }
}