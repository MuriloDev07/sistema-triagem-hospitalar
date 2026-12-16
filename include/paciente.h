#ifndef PACIENTE_H
#define PACIENTE_H

#define MAX_PACIENTES 50
#define TAM_NOME 100
#define TAM_DOC 20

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
} Paciente;

// Valida dados básicos e formato do documento (CPF ou Cartão SUS)
int paciente_validar_dados(const char nome[], int idade, TipoDocumento tipo_doc, const char doc[]);

// Exibe os dados formatados diretamente a partir da struct Paciente
void paciente_exibir_resumo(const Paciente *paciente);

// Converte enum para texto legível
const char *paciente_tipo_doc_para_str(TipoDocumento tipo_doc);

// Converte texto salvo no arquivo de volta para o enum
TipoDocumento paciente_str_para_tipo_doc(const char str[]);

#endif