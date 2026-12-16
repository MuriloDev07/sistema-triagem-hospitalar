#include <string.h>
#include "../include/estruturas.h"
#include "../include/arquivo.h"
#include "../include/abb.h"
#include "../include/pilha.h"
#include "../include/fila.h"

static NoABB *raiz_historico = NULL;
static Paciente pacientes[MAX_PACIENTES];
static int total_pacientes = 0, proximo_id_paciente = 1;

static Atendimento atendimentos_ativos[MAX_ATENDIMENTOS];

static int total_atendimentos_ativos = 0, proximo_id_atendimento = 1;

static PilhaHistorico historico_operacoes;

void triagem_inicializar (void) {
    pilha_inicializar(&historico_operacoes);
    raiz_historico = NULL;
    total_pacientes = 0;
    proximo_id_paciente = 1;
    proximo_id_atendimento = 1;
    total_atendimentos_ativos = 0;
}

int triagem_cadastrar (const char nome[], int idade, TipoDocumento tipo_doc, const char doc[]) {
    if (total_pacientes == MAX_PACIENTES) {
        return -1;
    }

    int resultado = paciente_validar_dados(nome, idade, tipo_doc, doc);
    if (resultado == 0) {
        return -1;
    }

    for (int i = 0; i < total_pacientes; i++) {
        if (pacientes[i].tipo_doc == tipo_doc) {
            const char *doc_existente = (tipo_doc == DOC_CPF) ? pacientes[i].doc.cpf : pacientes[i].doc.cartao_sus;
            
            if (strcmp(doc_existente, doc) == 0) {
                return -1;
            }
        }
    }

    pacientes[total_pacientes].id = proximo_id_paciente;
    pacientes[total_pacientes].idade = idade;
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

    int id_gerado = proximo_id_paciente;
    proximo_id_paciente++;
    total_pacientes++;
    
    return id_gerado;
}

int triagem_abrir_atendimento (int id, const char sintomas[], NivelRisco risco) {
    if (sintomas == NULL || sintomas[0] == '\0') return -1;
    if (strchr(sintomas, ';') != NULL) return -1;
    if (risco < RISCO_VERMELHO || risco > RISCO_AZUL) return -1;
    if (total_atendimentos_ativos >= MAX_ATENDIMENTOS) return -1;

    Paciente p;
    if (triagem_buscar_por_id(id, &p) == -1) return -1;

    Atendimento *novo = &atendimentos_ativos[total_atendimentos_ativos];
    novo->id_atendimento = proximo_id_atendimento++;
    novo->id_paciente = id;

    strncpy(novo->nome_paciente, p.nome, TAM_NOME - 1);
    novo->nome_paciente[TAM_NOME - 1] = '\0';

    strncpy(novo->sintomas, sintomas, TAM_SINTOMAS - 1);
    novo->sintomas[TAM_SINTOMAS - 1] = '\0';

    atendimento_obter_data_hora_atual(novo->data_hora, TAM_DATA_HORA);
    novo->risco = risco;
    novo->status = STATUS_AGUARDANDO;

    total_atendimentos_ativos++;

    pilha_empilhar(&historico_operacoes, OP_ABRIR_ATENDIMENTO, *novo);
    return novo->id_atendimento;
}

int triagem_chamar_proximo (void) {
    int indice_vencedor = -1;
    
    for (int i = 0; i < total_atendimentos_ativos; i++) {
        if (atendimentos_ativos[i].status == STATUS_AGUARDANDO) {
            if (indice_vencedor == -1 || atendimentos_ativos[i].risco < atendimentos_ativos[indice_vencedor].risco) {
                indice_vencedor = i;
            }
        }
    }
    if (indice_vencedor == -1) {
        return -1;
    }
    else {
        atendimentos_ativos[indice_vencedor].status = STATUS_EM_ATENDIMENTO;
        pilha_empilhar(&historico_operacoes, OP_CHAMAR_PROXIMO, atendimentos_ativos[indice_vencedor]);
        return atendimentos_ativos[indice_vencedor].id_atendimento;
    }
}

int triagem_finalizar_atendimento (int id_atendimento){
    int resultado = -1, indice = -1;

    for (int i = 0; i < total_atendimentos_ativos; i++) {
        if (atendimentos_ativos[i].id_atendimento == id_atendimento) {
            indice = i;
        }
    }

    if (indice != -1 && atendimentos_ativos[indice].status == STATUS_EM_ATENDIMENTO) {
        atendimentos_ativos[indice].status = STATUS_ATENDIDO;
        resultado = 1;
        raiz_historico = abb_inserir(raiz_historico, atendimentos_ativos[indice]);
        pilha_empilhar(&historico_operacoes, OP_FINALIZAR_ATENDIMENTO, atendimentos_ativos[indice]);
    }
    
    return resultado;
}

void triagem_listar_atendimentos_ativos (void) {
    for (int i = 0; i < total_atendimentos_ativos; i++) {
        if (atendimentos_ativos[i].status != STATUS_ATENDIDO) {
            atendimento_exibir_resumo(&atendimentos_ativos[i]);
        }
    }
}

void triagem_listar_historico_atendidos (void) {
    abb_listar_em_ordem(raiz_historico);
}

int triagem_desfazer_ultima_acao(void) {
    TipoOperacao operacao;
    Atendimento dados;

    // 1. Se a pilha estiver vazia, não há o que fazer
    if (pilha_desempilhar(&historico_operacoes, &operacao, &dados) == 0) return -1;

    // 2. Localiza o atendimento no vetor atendimentos_ativos[]
    int indice = -1;
    for (int i = 0; i < total_atendimentos_ativos; i++) {
        if (atendimentos_ativos[i].id_atendimento == dados.id_atendimento) {
            indice = i;
        }
    }
    if (indice == -1) return -1;

    // 3. Reverte conforme o tipo da última operação
    switch (operacao) {
    case OP_ABRIR_ATENDIMENTO:
        for (int i = indice; i < total_atendimentos_ativos - 1; i++) {
            atendimentos_ativos[i] = atendimentos_ativos[i + 1];
        }
        total_atendimentos_ativos--;
        break;
    
    case OP_CHAMAR_PROXIMO:
        atendimentos_ativos[indice].status = STATUS_AGUARDANDO;
        break;
    
    case OP_FINALIZAR_ATENDIMENTO:
        raiz_historico = abb_remover(raiz_historico, dados.id_atendimento);
        atendimentos_ativos[indice].status = STATUS_EM_ATENDIMENTO;
        break;

    default:
        return -1;
    }

    return dados.id_atendimento;
}

int triagem_buscar_por_id (int id, Paciente *destino) {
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

void triagem_listar_pacientes (void) {
    for (int i = 0; i < total_pacientes; i++) {
        paciente_exibir_resumo (&pacientes[i]);
    }
}

int triagem_total_aguardando (void) {
    int contador = 0;
    for (int i = 0; i < total_atendimentos_ativos; i++){
        if (atendimentos_ativos[i].status == STATUS_AGUARDANDO){
            contador++;
        }
    }
    return contador;
}

int triagem_total_cadastrados (void) {
    return total_pacientes;
}

int triagem_salvar_estado (const char caminho_pacientes[], const char caminho_atendidos[]) {
    if (caminho_pacientes == NULL || caminho_pacientes[0] == '\0') return 0;
    if (caminho_atendidos == NULL || caminho_atendidos[0] == '\0') return 0;

    int resultado_paciente = arquivo_salvar_pacientes(caminho_pacientes, pacientes, total_pacientes, proximo_id_paciente);
    int resultado_atendimento = arquivo_salvar_atendimentos(caminho_atendidos, atendimentos_ativos, total_atendimentos_ativos, raiz_historico, proximo_id_atendimento);

    return (resultado_paciente == 1 && resultado_atendimento == 1);
}

int triagem_carregar_estado (const char caminho_pacientes[], const char caminho_atendidos[]) {
    if (caminho_pacientes == NULL || caminho_pacientes[0] == '\0') return 0;
    if (caminho_atendidos == NULL || caminho_atendidos[0] == '\0') return 0;

    triagem_destruir();
    pilha_inicializar(&historico_operacoes);
    
    int resultado_paciente = arquivo_carregar_pacientes(caminho_pacientes, pacientes, &total_pacientes, &proximo_id_paciente);
    int resultado_atendimento = arquivo_carregar_atendimentos(caminho_atendidos, atendimentos_ativos, &total_atendimentos_ativos, &raiz_historico, &proximo_id_atendimento);

    if (resultado_paciente != 1 || resultado_atendimento != 1) {
        triagem_inicializar();
        return 0;
    }    
    if (total_pacientes < 0 || total_pacientes > MAX_PACIENTES || proximo_id_paciente < 1) {
        triagem_inicializar();
        return 0;
    }

    if (total_atendimentos_ativos < 0 || total_atendimentos_ativos > MAX_ATENDIMENTOS || proximo_id_atendimento < 1) {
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
    pilha_liberar(&historico_operacoes);
}