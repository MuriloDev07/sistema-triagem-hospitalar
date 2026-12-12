#ifndef PACIENTE_H
#define PACIENTE_H

#define MAX_PACIENTES 50
#define TAM_NOME 100
#define TAM_DOC 20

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
} StatusPaciente;

typedef enum {
    DOC_CPF = 1,
    DOC_SUS = 2
} TipoDocumento;

typedef union {
    char cpf[15];        // Ex: 000.000.000-00 ou 11 digitos
    char cartao_sus[20]; // Ex: 15 digitos do CNS
} DocumentoPaciente;

typedef struct {
    int id;
    char nome[TAM_NOME];
    int idade;
    TipoDocumento tipo_doc;
    DocumentoPaciente doc;
    NivelRisco risco;
    StatusPaciente status;
} Paciente;

// Avalia um sintoma em texto livre e retorna o NivelRisco correspondente (ou -1 se não reconhecido)
int paciente_avaliar_sintoma(const char sintoma[]);

// Retorna o nível de risco mais grave entre dois riscos (menor valor numérico do enum)
int paciente_mais_grave(NivelRisco r1, NivelRisco r2);

// Retorna o sintoma pelo índice (ou NULL caso o índice não seja encontrado)
const char* paciente_obter_sintoma_por_indice(int indice);

// Valida dados básicos e formato do documento (CPF ou Cartão SUS)
int paciente_validar_dados(const char nome[], int idade, TipoDocumento tipo_doc, const char doc[], NivelRisco risco);

// Exibe os dados formatados diretamente a partir da struct Paciente
void paciente_exibir_resumo(const Paciente *paciente);

#endif