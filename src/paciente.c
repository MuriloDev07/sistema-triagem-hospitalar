#include "../include/paciente.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    const char *nome;
    NivelRisco risco;
} Sintomas;

static const Sintomas TABELA_SINTOMAS[] = {
    {"dor no peito", RISCO_VERMELHO},
    {"falta de ar", RISCO_VERMELHO},
    {"febre", RISCO_AMARELO},
    {"fratura", RISCO_AMARELO},
    {"dor de cabeca", RISCO_VERDE},
    {"tosse", RISCO_VERDE},
    {"troca de receita", RISCO_AZUL},
    {"retorno de exame", RISCO_AZUL},
};

static const int TOTAL_SINTOMAS = (sizeof(TABELA_SINTOMAS) / sizeof(TABELA_SINTOMAS[0]));

int paciente_avaliar_sintoma(const char sintoma[]) {
    char normalizado[64] = {0};

    if (sintoma == NULL || sintoma[0] == '\0') {
        return -1;
    }

    int i = 0;
    while (sintoma[i] != '\0' && i < (int)sizeof(normalizado) - 1) {
        normalizado[i] = (char) tolower((unsigned char) sintoma[i]);
        i++;
    }
    normalizado[i] = '\0';

    for (int i = 0; i < TOTAL_SINTOMAS; i++) {
        if (strcmp(normalizado, TABELA_SINTOMAS[i].nome) == 0) {
            return TABELA_SINTOMAS[i].risco;
        }
    }
    return -1;
}

int paciente_mais_grave(NivelRisco r1, NivelRisco r2) {
    if (r1 < RISCO_VERMELHO || r1 > RISCO_AZUL || r2 < RISCO_VERMELHO || r2 > RISCO_AZUL) {
        return -1;
    }

    if (r1 < r2) {
        return r1;
    }
    return r2;
}

const char* paciente_obter_sintoma_por_indice(int indice) {
    if (indice < 0 || indice >= TOTAL_SINTOMAS) {
        return NULL;
    }
    return TABELA_SINTOMAS[indice].nome;
}

int paciente_validar_dados (const char nome[], int idade, TipoDocumento tipo_doc, const char doc[], NivelRisco risco)
{
    // Nome não pode ser nulo nem vazio
    if (nome == NULL || nome[0] == '\0') {
        return 0;
    }

    if (doc == NULL || doc[0] == '\0') {
        return 0;
    }

    if (tipo_doc != DOC_CPF && tipo_doc != DOC_SUS) {
        return 0;
    }

    // Idade entre 0 e 130
    if (idade < 0 || idade > 130) {
        return 0;
    }

    // Nível de risco entre RISCO_VERMELHO (1) e RISCO_AZUL (4)
    if (risco < RISCO_VERMELHO || risco > RISCO_AZUL) {
        return 0;
    }

    return 1;
}


void paciente_exibir_resumo (const Paciente *paciente)
{
    if (paciente == NULL) { return; }

    const char *rotulo_doc = (paciente->tipo_doc == DOC_SUS) ? "Cartão SUS" : "CPF";
    const char *valor_doc = (paciente->tipo_doc == DOC_SUS) ? paciente->doc.cartao_sus : paciente->doc.cpf;

    const char *texto_risco;
    const char *texto_status;

    // Descrição em texto do risco
    switch (paciente->risco)
    {
    case RISCO_VERMELHO:
        texto_risco = "Vermelho";
        break;
    
    case RISCO_AMARELO:
        texto_risco = "Amarelo";
        break;
    
    case RISCO_VERDE:
        texto_risco = "Verde";
        break;
    
    case RISCO_AZUL:
        texto_risco = "Azul";
        break;

    default:
        texto_risco = "Desconhecido";
        break;
    }

    // Descrição em texto do status
    switch (paciente->status)
    {
    case STATUS_AGUARDANDO:
        texto_status = "Aguardando";
        break;
    
    case STATUS_EM_ATENDIMENTO:
        texto_status = "Em atendimento";
        break;
    
    case STATUS_ATENDIDO:
        texto_status = "Atendido";
        break;

    default:
        texto_status = "Desconhecido";
        break;
    }

    printf("ID: %d\n", paciente->id);
    printf("Nome: %s\n", paciente->nome);
    printf("Idade: %d\n", paciente->idade);
    printf("Tipo do Documento: %s\n", rotulo_doc);
    printf("Documento: %s\n", valor_doc);
    printf("Risco: %s\n", texto_risco);
    printf("Status: %s\n", texto_status);
    printf("------------------------\n");
}