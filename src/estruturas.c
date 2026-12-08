#include <string.h>
#include "../include/estruturas.h"

static int ids[MAX_PACIENTES], total_pacientes = 0, proximo_id = 1;
static char nomes[MAX_PACIENTES][TAM_NOME], docs[MAX_PACIENTES][TAM_DOC];
static int idades[MAX_PACIENTES], niveis_riscos[MAX_PACIENTES], statuses[MAX_PACIENTES];

void triagem_inicializar (void) {
    total_pacientes = 0;
    proximo_id = 1;
}

int triagem_cadastrar (const char nome[], int idade, const char doc[], int nivel_risco) {
    if (total_pacientes == MAX_PACIENTES) {
        return -1;
    }

    int resultado = paciente_validar_dados(nome, idade, nivel_risco);
    if (resultado == 0) {
        return -1;
    }

    ids[total_pacientes] = proximo_id;
    idades[total_pacientes] = idade;
    niveis_riscos[total_pacientes] = nivel_risco;
    statuses[total_pacientes] = STATUS_AGUARDANDO;
    
    strncpy(nomes[total_pacientes], nome, TAM_NOME - 1);
    nomes[total_pacientes][TAM_NOME - 1] = '\0';

    strncpy(docs[total_pacientes], doc, TAM_DOC - 1);
    docs[total_pacientes][TAM_DOC - 1] = '\0';

    int id_gerado = proximo_id;
    proximo_id++;
    total_pacientes++;
    
    return id_gerado;
}

int triagem_chamar_proximo (void) {
    int indice_vencedor = -1;
    
    for (int i = 0; i < total_pacientes; i++) {
        if (statuses[i] == STATUS_AGUARDANDO) {
            if (indice_vencedor == -1 || niveis_riscos[i] < niveis_riscos[indice_vencedor]) {
                indice_vencedor = i;
            }
        }
    }
    if (indice_vencedor == -1) {
        return -1;
    }
    else {
        statuses[indice_vencedor] = STATUS_EM_ATENDIMENTO;
        return ids[indice_vencedor];
    }
}

int triagem_finalizar_atendimento (int id){
    for (int i = 0; i < total_pacientes ;i++){
        if (ids[i] == id){
            if(statuses[i] == STATUS_EM_ATENDIMENTO){
                statuses[i] = STATUS_ATENDIDO;
                return 1;
            }
        }
        return -1;
    }
}

int triagem_buscar_por_id (int id) {
    (void) id;
    return -1; // Temporário apenas para subir o esqueleto da função
}

int triagem_buscar_por_id (int id) {
    int indice_encontrado = -1;
    for (int i = 0; i < total_pacientes; i++) {
        if (ids[i] == id) {
            indice_encontrado = i;
        }
    }
    if (indice_encontrado == -1) {
        return -1;
    }
    return indice_encontrado;
}

void triagem_listar_todos (void) {
    for (int i = 0; i < total_pacientes; i++) {
        paciente_exibir_resumo (ids[i], nomes[i], idades[i], docs[i], niveis_riscos[i], statuses[i]);
    }
}

int triagem_total_aguardando (void) {
    int contador = 0;
    for (int i = 0; i < total_pacientes; i++){
        if (statuses[i] == STATUS_AGUARDANDO){
            contador++;
        }
    }
    return contador;
}