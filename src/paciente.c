#include "../include/paciente.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef struct {
    const char *nome;
    NivelRisco risco;
} SintomaClinico;

static const SintomaClinico TABELA_SINTOMAS[] = {
    {"lesoes graves", RISCO_VERMELHO},
    {"febre",         RISCO_AMARELO},
    {"tontura",       RISCO_AMARELO},
    {"acidentes",     RISCO_AMARELO},
    {"nausea",        RISCO_VERDE},
    {"fraqueza",      RISCO_VERDE},
    {"escoriacoes",   RISCO_VERDE},
    {"lesoes leves",  RISCO_VERDE},
    {"tosse",         RISCO_AZUL}
};

static const int TOTAL_SINTOMAS = (int)(sizeof(TABELA_SINTOMAS) / sizeof(TABELA_SINTOMAS[0]));

static void normalizar_minusculas(const char origem[], char destino[], size_t tam_destino) {
    size_t i = 0;
    while (i + 1 < tam_destino && origem[i] != '\0') {
        destino[i] = (char)tolower((unsigned char)origem[i]);
        i++;
    }
    destino[i] = '\0';
}

NivelRisco paciente_avaliar_sintoma(const char sintoma[], int *encontrado) {
    if (encontrado != NULL) {
        *encontrado = 0;
    }
    if (sintoma == NULL || sintoma[0] == '\0') {
        return RISCO_AZUL;
    }

    char sintoma_normalizado[64];
    normalizar_minusculas(sintoma, sintoma_normalizado, sizeof(sintoma_normalizado));

    for (int i = 0; i < TOTAL_SINTOMAS; i++) {
        if (strcmp(sintoma_normalizado, TABELA_SINTOMAS[i].nome) == 0) {
            if (encontrado != NULL) {
                *encontrado = 1;
            }
            return TABELA_SINTOMAS[i].risco;
        }
    }

    return RISCO_AZUL;
}

NivelRisco paciente_mais_grave(NivelRisco atual, NivelRisco novo) {
    return (novo < atual) ? novo : atual;
}

int paciente_total_sintomas_conhecidos(void) {
    return TOTAL_SINTOMAS;
}

const char *paciente_obter_nome_sintoma(int indice) {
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

    const char *texto_risco = "Desconhecido";
    const char *texto_status = "Desconhecido";

    // Descrição em texto do risco
    switch (paciente->risco) {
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
    switch (paciente->status) {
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