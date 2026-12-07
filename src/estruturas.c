#include <string.h>
#include "../include/estruturas.h"
#include <stdio.h>

static int ids[MAX_PACIENTES], total_pacientes = 0;
static char nomes[MAX_PACIENTES][TAM_NOME], docs[MAX_PACIENTES][TAM_DOC];
static int idades[MAX_PACIENTES], niveis_riscos[MAX_PACIENTES], statuses[MAX_PACIENTES];

int triagem_buscar_por_id (int id) {
    for (int i = 0; i < total_pacientes; i++) {
        if (ids[i] == id) {
            return i;
        }
    }
    return -1;
}

void triagem_listar_todos (void) {
    if (total_pacientes == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }

    for (int i = 0; i < total_pacientes; i++) {
        paciente_exibir_resumo (ids[i], nomes[i], idades[i], docs[i], niveis_riscos[i], statuses[i]);
        printf("\n");
    }
}