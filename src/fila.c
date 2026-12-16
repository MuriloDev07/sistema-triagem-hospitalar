#include "../include/fila.h"
#include <stdlib.h>
#include <time.h>

void fila_inicializar (FilaAtendimento *fila) {
    if (fila == NULL) return;

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}

int fila_vazia (FilaAtendimento *fila) {
    return (fila == NULL || fila->inicio == NULL || fila->fim == NULL);
}

static time_t converter_data_hora (const char data_hora[]) {
    
}

int fila_enfileirar (FilaAtendimento *fila, Atendimento dados) {
    if (fila == NULL) return 0;


}

int fila_desenfileira_prioritario (FilaAtendimento *fila, Atendimento *destino) {
    if (fila == NULL) return 0;


}

int fila_remover_por_id (FilaAtendimento *fila, int id_atendimento, Atendimento *destino) {
    if (fila == NULL) return 0;


}

NoAtendimento* fila_buscar_por_id (FilaAtendimento *fila, int id_atendimento) {
    if (fila == NULL) return 0;


}

void fila_listar (const FilaAtendimento *fila) {

}

void fila_liberar (FilaAtendimento *fila) {

}