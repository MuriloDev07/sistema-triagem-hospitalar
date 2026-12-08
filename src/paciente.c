#include "../include/paciente.h"
#include <stdio.h>

int paciente_validar_dados (const char nome[], int idade, int nivel_risco)
{
    // Nome não pode ser nulo nem vazio
    if (nome == NULL || nome[0] == '\0') {
        return 0;
    }

    // Idade entre 0 e 130
    if (idade < 0 || idade > 130) {
        return 0;
    }

    // Nível de risco entre RISCO_VERMELHO (1) e RISCO_AZUL (4)
    if (nivel_risco < RISCO_VERMELHO || nivel_risco > RISCO_AZUL) {
        return 0;
    }

    return 1;
}


void paciente_exibir_resumo (int id, const char nome[], int idade, const char doc[], int risco, int status)
{
    if (nome == NULL || doc == NULL) {
        return;
    }

    const char *texto_risco;
    const char *texto_status;

    // Descrição em texto do risco
    if (risco == RISCO_VERMELHO) {
        texto_risco = "Vermelho";
    }
    else if (risco == RISCO_AMARELO) {
        texto_risco = "Amarelo";
    }
    else if (risco == RISCO_VERDE) {
        texto_risco = "Verde";
    }
    else if (risco == RISCO_AZUL) {
        texto_risco = "Azul";
    }
    else {
        texto_risco = "Desconhecido";
    }

    // Descrição em texto do status
    if (status == STATUS_AGUARDANDO) {
        texto_status = "Aguardando";
    }
    else if (status == STATUS_EM_ATENDIMENTO) {
        texto_status = "Em atendimento";
    }
    else if (status == STATUS_ATENDIDO) {
        texto_status = "Atendido";
    }
    else {
        texto_status = "Desconhecido";
    }

    printf("ID: %d\n", id);
    printf("Nome: %s\n", nome);
    printf("Idade: %d\n", idade);
    printf("Documento: %s\n", doc);
    printf("Risco: %s\n", texto_risco);
    printf("Status: %s\n", texto_status);
    printf("------------------------\n");
}