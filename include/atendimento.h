#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "paciente.h"

#define TAM_DATA_HORA 20
#define TAM_SINTOMAS 128

typedef enum {
    RISCO_VERMELHO = 1,
    RISCO_AMARELO = 2,
    RISCO_VERDE = 3,
    RISCO_AZUL = 4
} NivelRisco;

typedef enum {
    STATUS_AGUARDANDO = 0,
    STATUS_EM_ATENDIMENTO = 1,
    STATUS_ATENDIDO = 2
} StatusAtendimento;

typedef struct {
    int id_atendimento;
    int id_paciente;
    char nome_paciente[TAM_NOME];
    char data_hora[TAM_DATA_HORA];
    char sintomas[TAM_SINTOMAS];
    NivelRisco risco;
    StatusAtendimento status;
} Atendimento;

// Preenche buffer destino com data/hora atual ("DD/MM/AAAA HH:MM")
void atendimento_obter_data_hora_atual(char destino[], int tam_destino);

void atendimento_exibir_resumo(const Atendimento *atendimento);

#endif