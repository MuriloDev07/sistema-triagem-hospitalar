#include "../include/paciente.h"
#include <stdio.h>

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
    if (paciente->risco == RISCO_VERMELHO) {
        texto_risco = "Vermelho";
    }
    else if (paciente->risco == RISCO_AMARELO) {
        texto_risco = "Amarelo";
    }
    else if (paciente->risco == RISCO_VERDE) {
        texto_risco = "Verde";
    }
    else if (paciente->risco == RISCO_AZUL) {
        texto_risco = "Azul";
    }
    else {
        texto_risco = "Desconhecido";
    }

    // Descrição em texto do status
    if (paciente->status == STATUS_AGUARDANDO) {
        texto_status = "Aguardando";
    }
    else if (paciente->status == STATUS_EM_ATENDIMENTO) {
        texto_status = "Em atendimento";
    }
    else if (paciente->status == STATUS_ATENDIDO) {
        texto_status = "Atendido";
    }
    else {
        texto_status = "Desconhecido";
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