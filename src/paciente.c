#include "../include/paciente.h"
#include <stdio.h>
#include <string.h>

int paciente_validar_dados (const char nome[], int idade, TipoDocumento tipo_doc, const char doc[])
{
    // Nome não pode ser nulo nem vazio
    if (nome == NULL || nome[0] == '\0') {
        return 0;
    }

    // Documento não pode ser nulo nem vazio
    if (doc == NULL || doc[0] == '\0') {
        return 0;
    }

    // Bloqueia o delimitador ';' para não corromper a persistência em arquivo
    if (strchr(nome, ';') != NULL || strchr(doc, ';') != NULL) {
        return 0;
    }

    // Tipo do documento só pode ser CPF ou Cartao do SUS
    if (tipo_doc != DOC_CPF && tipo_doc != DOC_SUS) {
        return 0;
    }

    // Idade entre 0 e 130
    if (idade < 0 || idade > 130) {
        return 0;
    }

    return 1;
}


void paciente_exibir_resumo (const Paciente *paciente) {
    if (paciente == NULL) return;

    const char *valor_doc = (paciente->tipo_doc == DOC_SUS) ? paciente->doc.cartao_sus : paciente->doc.cpf;

    printf("ID: %d\n", paciente->id);
    printf("Nome: %s\n", paciente->nome);
    printf("Idade: %d\n", paciente->idade);
    printf("Tipo do Documento: %s\n", paciente_tipo_doc_para_str(paciente->tipo_doc));
    printf("Documento: %s\n", valor_doc);
    printf("------------------------\n");
}

const char *paciente_tipo_doc_para_str(TipoDocumento tipo_doc) {
    switch (tipo_doc) {
    case DOC_CPF: return "DOC_CPF";
    case DOC_SUS: return "DOC_SUS";
    default: return "DOC_DESCONHECIDO";
    }
}

TipoDocumento paciente_str_para_tipo_doc(const char str[]) {
    if (str == NULL) return DOC_CPF;
    if (strcmp(str, "DOC_CPF") == 0) return DOC_CPF;
    if (strcmp(str, "DOC_SUS") == 0) return DOC_SUS;
    return DOC_CPF;
}