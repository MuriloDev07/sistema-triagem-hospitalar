#ifndef FILA_H
#define FILA_H

#include "atendimento.h"

typedef struct NoAtendimento {
    Atendimento dados;
    struct NoAtendimento *proximo;
} NoAtendimento;

typedef struct FilaAtendimento {
    NoAtendimento *inicio;
    NoAtendimento *fim;
    int tamanho;
} FilaAtendimento;

void fila_inicializar(FilaAtendimento *fila);

int fila_vazia(const FilaAtendimento *fila);

int fila_enfileirar(FilaAtendimento *fila, Atendimento dados);

int fila_desenfileira_prioritario (FilaAtendimento *fila, Atendimento *destino);

int fila_remover_por_id (FilaAtendimento *fila, int id_atendimento, Atendimento *destino);

NoAtendimento* fila_buscar_por_id (FilaAtendimento *fila, int id_atendimento);

void fila_listar (const FilaAtendimento *fila);

void fila_liberar (FilaAtendimento *fila); 

#endif