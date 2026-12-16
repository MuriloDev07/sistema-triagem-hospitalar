#include "../include/fila.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

// Converte a string "DD/MM/AAAA HH:MM" em timestamp e calcula quantos minutos se passaram
static double calcular_minutos_espera(const char data_hora[]) {
    int dia, mes, ano, hora, min;
    if (data_hora == NULL || sscanf(data_hora, "%d/%d/%d %d:%d", &dia, &mes, &ano, &hora, &min) != 5) {
        return 0.0;
    }

    struct tm info = {0};
    info.tm_mday = dia;
    info.tm_mon  = mes - 1;    // struct tm: meses de 0 a 11
    info.tm_year = ano - 1900; // struct tm: anos desde 1900
    info.tm_hour = hora;
    info.tm_min  = min;
    info.tm_isdst = -1;

    time_t chegada = mktime(&info);
    double minutos = difftime(time(NULL), chegada) / 60.0;
    return (minutos > 0.0) ? minutos : 0.0;
}

// Fórmula composta: combina gravidade clínica, tempo de espera, idade e desempate por ordem de chegada
static double atendimento_calcular_prioridade(const Atendimento *a) {
    double pontos_risco   = (5 - a->risco) * 1000.0;                      // 4000 (Vermelho) a 1000 (Azul)
    double pontos_tempo   = calcular_minutos_espera(a->data_hora) * 50.0; // +50 pts/min (anti-starvation)
    double pontos_impacto = a->idade_paciente * 2.0;                      // +2 pts por ano de idade (Colocar entre menores de 5 e maiores de 60)
    double ordem_chegada  = a->id_atendimento * 0.01;                     // Menor ID vence 

    return pontos_risco + pontos_tempo + pontos_impacto - ordem_chegada;
}

void fila_inicializar(FilaAtendimento *fila) {
    if (fila == NULL) return;

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}

int fila_vazia(const FilaAtendimento *fila) {
    return (fila == NULL || fila->inicio == NULL);
}

int fila_enfileirar(FilaAtendimento *fila, Atendimento dados) {
    if (fila == NULL) return 0; // Valida antes do malloc para evitar memory leak

    NoAtendimento *novo = malloc(sizeof(NoAtendimento));
    if (novo == NULL) return 0;

    novo->dados = dados;
    novo->proximo = NULL;

    if (fila_vazia(fila)) {
        fila->inicio = novo;
        fila->fim = novo;
    } else {
        fila->fim->proximo = novo;
        fila->fim = novo;
    }

    fila->tamanho++;
    return 1;
}

int fila_desenfileira_prioritario(FilaAtendimento *fila, Atendimento *destino) {
    if (fila_vazia(fila)) return 0;

    NoAtendimento *anterior = NULL;
    NoAtendimento *atual = fila->inicio;

    NoAtendimento *anterior_melhor = NULL;
    NoAtendimento *melhor = fila->inicio;
    double maior_prioridade = atendimento_calcular_prioridade(&melhor->dados);

    // 1. Varre toda a fila buscando o nó com a maior prioridade calculada no momento atual
    while (atual != NULL) {
        double prioridade_atual = atendimento_calcular_prioridade(&atual->dados);
        if (prioridade_atual > maior_prioridade) {
            maior_prioridade = prioridade_atual;
            melhor = atual;
            anterior_melhor = anterior;
        }

        anterior = atual;
        atual = atual->proximo;
    }

    // 2. Desconecta o nó vencedor ajustando inicio e fim
    if (anterior_melhor == NULL) {
        fila->inicio = melhor->proximo;
    } else {
        anterior_melhor->proximo = melhor->proximo;
    }

    if (melhor == fila->fim) {
        fila->fim = anterior_melhor;
    }

    // 3. Entrega cópia dos dados se o chamador solicitou e libera memória
    if (destino != NULL) {
        *destino = melhor->dados;
    }

    free(melhor);
    fila->tamanho--;
    return 1;
}

int fila_remover_por_id(FilaAtendimento *fila, int id_atendimento, Atendimento *destino) {
    if (fila_vazia(fila)) return 0;

    NoAtendimento *anterior = NULL;
    NoAtendimento *atual = fila->inicio;

    // 1. Primeiro caminha até encontrar o nó com o ID desejado
    while (atual != NULL && atual->dados.id_atendimento != id_atendimento) {
        anterior = atual;
        atual = atual->proximo;
    }

    // Se chegou ao fim sem encontrar, não há o que remover
    if (atual == NULL) return 0;

    // 2. Desconecta o nó encontrado
    if (anterior == NULL) {
        fila->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    if (atual == fila->fim) {
        fila->fim = anterior;
    }

    // 3. Copia os dados (se solicitado) e sempre libera o nó da memória
    if (destino != NULL) {
        *destino = atual->dados;
    }

    free(atual);
    fila->tamanho--;
    return 1;
}

NoAtendimento* fila_buscar_por_id(const FilaAtendimento *fila, int id_atendimento) {
    if (fila == NULL) return NULL;

    NoAtendimento *atual = fila->inicio;
    while (atual != NULL) {
        if (atual->dados.id_atendimento == id_atendimento) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

void fila_listar(const FilaAtendimento *fila) {
    if (fila_vazia(fila)) return;

    const NoAtendimento *atual = fila->inicio;
    while (atual != NULL) {
        atendimento_exibir_resumo(&atual->dados);
        atual = atual->proximo;
    }
}

void fila_liberar(FilaAtendimento *fila) {
    if (fila == NULL) return;

    NoAtendimento *atual = fila->inicio;
    while (atual != NULL) {
        NoAtendimento *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}