#include <string.h>
#include "../include/estruturas.h"
#include "../include/arquivo.h"
#include "../include/abb.h"

static NoABB *raiz_historico = NULL;
static Paciente pacientes[MAX_PACIENTES];
static int total_pacientes = 0, proximo_id = 1;

void triagem_inicializar (void) {
    raiz_historico = NULL;
    total_pacientes = 0;
    proximo_id = 1;
}

int triagem_cadastrar (const char nome[], int idade, TipoDocumento tipo_doc, const char doc[], NivelRisco risco) {
    if (total_pacientes == MAX_PACIENTES) {
        return -1;
    }

    int resultado = paciente_validar_dados(nome, idade, tipo_doc, doc, risco);
    if (resultado == 0) {
        return -1;
    }

    pacientes[total_pacientes].id = proximo_id;
    pacientes[total_pacientes].idade = idade;
    pacientes[total_pacientes].risco = risco;
    pacientes[total_pacientes].status = STATUS_AGUARDANDO;
    pacientes[total_pacientes].tipo_doc = tipo_doc;
    
    strncpy(pacientes[total_pacientes].nome, nome, TAM_NOME - 1);
    pacientes[total_pacientes].nome[TAM_NOME - 1] = '\0';

    if (tipo_doc == DOC_CPF) {
        strncpy(pacientes[total_pacientes].doc.cpf, doc, sizeof(pacientes[total_pacientes].doc.cpf) - 1);
        pacientes[total_pacientes].doc.cpf[sizeof(pacientes[total_pacientes].doc.cpf) - 1] = '\0';
    } else if (tipo_doc == DOC_SUS) {
        strncpy(pacientes[total_pacientes].doc.cartao_sus, doc, sizeof(pacientes[total_pacientes].doc.cartao_sus) - 1);
        pacientes[total_pacientes].doc.cartao_sus[sizeof(pacientes[total_pacientes].doc.cartao_sus) - 1] = '\0';
    }

    int id_gerado = proximo_id;
    proximo_id++;
    total_pacientes++;
    
    return id_gerado;
}

int triagem_chamar_proximo (void) {
    int indice_vencedor = -1;
    
    for (int i = 0; i < total_pacientes; i++) {
        if (pacientes[i].status == STATUS_AGUARDANDO) {
            if (indice_vencedor == -1 || pacientes[i].risco < pacientes[indice_vencedor].risco) {
                indice_vencedor = i;
            }
        }
    }
    if (indice_vencedor == -1) {
        return -1;
    }
    else {
        pacientes[indice_vencedor].status = STATUS_EM_ATENDIMENTO;
        return pacientes[indice_vencedor].id;
    }
}

int triagem_finalizar_atendimento (int id){
    int resultado = -1;
    int indice = triagem_buscar_por_id(id, NULL);

    if (indice != -1 && pacientes[indice].status == STATUS_EM_ATENDIMENTO) {
        pacientes[indice].status = STATUS_ATENDIDO;
        resultado = 1;
        raiz_historico = abb_inserir(raiz_historico, pacientes[indice]);
    }
    
    return resultado;
}

int triagem_buscar_por_id (int id, Paciente *destino) {
    const NoABB *no = abb_buscar(raiz_historico, id);
    if (no != NULL ) {
        if (destino != NULL) {
            *destino = no->paciente;
        }
        return no->paciente.id;
    }

    int indice_encontrado = -1;
    for (int i = 0; i < total_pacientes; i++) {
        if (pacientes[i].id == id) {
            indice_encontrado = i;
        }
    }
    if (indice_encontrado != -1 && destino != NULL) {
        *destino = pacientes[indice_encontrado];
    }

    return indice_encontrado;
}

void triagem_listar_todos (void) {
    for (int i = 0; i < total_pacientes; i++) {
        paciente_exibir_resumo (&pacientes[i]);
    }
}

int triagem_total_aguardando (void) {
    int contador = 0;
    for (int i = 0; i < total_pacientes; i++){
        if (pacientes[i].status == STATUS_AGUARDANDO){
            contador++;
        }
    }
    return contador;
}

int triagem_total_cadastrados (void) {
    return total_pacientes;
}

void triagem_listar_historico_atendidos (void) {
    abb_listar_em_ordem(raiz_historico);
}

int triagem_salvar_estado (const char caminho[]) {
    if (caminho == NULL || caminho[0] == '\0') {
        return 0;
    }
    return arquivo_salvar_dados(caminho, pacientes, total_pacientes, proximo_id);
}

int triagem_carregar_estado (const char caminho[]) {
    if (caminho == NULL || caminho[0] == '\0') {
        return 0;
    }
    
    int resultado = arquivo_carregar_dados(caminho, pacientes, &total_pacientes, &proximo_id);

    if (resultado != 1) {
        triagem_inicializar();
        return 0;
    }    
    if (total_pacientes < 0 || total_pacientes > MAX_PACIENTES || proximo_id < 1) {
        triagem_inicializar();
        return 0;
    }

    return 1;
}

void triagem_destruir(void) {
    if (raiz_historico != NULL) {
        abb_liberar(raiz_historico);
        raiz_historico = NULL;
    }
}