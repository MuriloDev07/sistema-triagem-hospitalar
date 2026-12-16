#ifndef ATENDIMENTO_H
#define ATENDIMENTO_H

#include "paciente.h"

#define TAM_DATA_HORA 20
#define TAM_SINTOMAS 128
#define MAX_ATENDIMENTOS 100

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
    int idade_paciente;
    char nome_paciente[TAM_NOME];
    char data_hora[TAM_DATA_HORA];
    char sintomas[TAM_SINTOMAS];
    NivelRisco risco;
    StatusAtendimento status;
} Atendimento;

// Preenche buffer destino com data/hora atual ("DD/MM/AAAA HH:MM")
void atendimento_obter_data_hora_atual(char destino[], int tam_destino);

void atendimento_exibir_resumo(const Atendimento *atendimento);

int atendimento_avaliar_sintoma(const char sintoma[]);

int atendimento_mais_grave(NivelRisco r1, NivelRisco r2);

const char *atendimento_obter_sintoma_por_indice(int indice);

int atendimento_calcular_sintoma_cruzado(const char sintoma[][TAM_SINTOMAS], int qnt_sintomas, int idade);

// Converte enum para texto legível
const char *atendimento_risco_para_str(NivelRisco risco);
const char *atendimento_status_para_str(StatusAtendimento status);

// Converte texto salvo no arquivo de volta para o enum
NivelRisco atendimento_str_para_risco(const char str[]);
StatusAtendimento atendimento_str_para_status(const char str[]);

#endif