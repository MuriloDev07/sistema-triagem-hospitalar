#include "../include/arquivo.h"
#include <stdio.h>
#include <string.h>

static void callback_gravar_atendimento (const Atendimento *atendimento, void *contexto) {
    if (atendimento == NULL || contexto == NULL) return;
    FILE *fp = (FILE *)contexto;

    fprintf(fp, "%d;%d;%s;%s;%s;%s;%s\n",
        (int)atendimento->id_atendimento,
        (int)atendimento->id_paciente,
        atendimento->nome_paciente,
        atendimento->data_hora,
        atendimento->sintomas,
        atendimento_risco_para_str(atendimento->risco),
        atendimento_status_para_str(atendimento->status));
}

int arquivo_salvar_pacientes (const char caminho[], const Paciente pacientes[], int total_pacientes, int proximo_id) {
    if (caminho == NULL || caminho[0] == '\0' || pacientes == NULL) return 0;
    
    FILE *fp = fopen(caminho, "w"); // "w" = abre para escrita (cria ou sobrescreve)
    if (fp == NULL) return 0;
    
    // 1. Escreve o proximo_id na primeira linha
    fprintf(fp, "%d\n", proximo_id);

    // 2. Escreve cada paciente (1 por linha, separado por ;)
    for (int i = 0; i < total_pacientes; i++) {
        const char *doc_str = (pacientes[i]. tipo_doc == DOC_CPF) ? pacientes[i].doc.cpf : pacientes[i].doc.cartao_sus;

        fprintf(fp, "%d;%s;%d;%s;%s\n",
            pacientes[i].id,
            pacientes[i].nome,
            pacientes[i].idade,
            paciente_tipo_doc_para_str((int)pacientes[i].tipo_doc),
            doc_str);
    }
    
    fclose(fp);
    return 1;
}

int arquivo_carregar_pacientes (const char caminho[], Paciente pacientes[], int *total_pacientes, int *proximo_id) {
    if (caminho == NULL || caminho[0] == '\0' || pacientes == NULL || proximo_id == NULL || total_pacientes == NULL) return 0;
    
    FILE *fp = fopen(caminho, "r"); // "r" = abre para leitura
    if (fp == NULL) return 0;
    
        char linha[512];
        // 1. Lê a primeira linha contendo o proximo_id
        if (fgets(linha, sizeof(linha), fp) == NULL || sscanf(linha, "%d", proximo_id) != 1) {
            fclose(fp);
            return 0;
        }
    
        *total_pacientes = 0;

        // 2. Lê linha por linha até o fim do arquivo
        while (fgets(linha, sizeof(linha), fp) != NULL && *total_pacientes < MAX_PACIENTES) {
            Paciente p = {0};
            char tipo_buf[TAM_DOC] = {0}, doc_buf[TAM_DOC] = {0}; 
            
            int lidos = sscanf(linha, "%d;%99[^;];%d;%15[^;];%19[^\n]",
            &p.id, p.nome, &p.idade, tipo_buf, doc_buf);

            if (lidos == 5) {
                p.tipo_doc = paciente_str_para_tipo_doc(tipo_buf);
                if (p.tipo_doc == DOC_CPF) {
                    strncpy(p.doc.cpf, doc_buf, sizeof(p.doc.cpf) - 1);
                } else {
                    strncpy(p.doc.cartao_sus, doc_buf, sizeof(p.doc.cartao_sus) - 1);
                }

                pacientes[*total_pacientes] = p;
                (*total_pacientes)++; // Parênteses obrigatórios para acessar o valor para poder incrementá-lo!
            }
        }
        
        fclose(fp);
        return 1;
    }
    
int arquivo_salvar_atendimentos (const char caminho[], const Atendimento ativos[], int total_ativos, NoABB *raiz_historico, int proximo_id) {
    if (caminho == NULL || caminho[0] == '\0' || ativos == NULL) return 0;

    FILE *fp = fopen(caminho, "w");
    if (fp == NULL) return 0;

    fprintf(fp, "%d\n", proximo_id);

    for (int i = 0; i < total_ativos; i++) {
        if (ativos[i].status != STATUS_ATENDIDO) callback_gravar_atendimento(&ativos[i], fp);
    }
    abb_percorrer_pre_ordem(raiz_historico, callback_gravar_atendimento, fp);

    fclose(fp);
    return 1;
}

int arquivo_carregar_atendimentos (const char caminho[], Atendimento ativos[], int *total_ativos, NoABB **raiz_historico, int *proximo_id) {
    if (caminho == NULL || caminho[0] == '\0' || ativos == NULL || total_ativos == NULL || raiz_historico == NULL || proximo_id == NULL) return 0;

    FILE *fp = fopen(caminho, "r");
    if (fp == NULL) return 0;

    char linha[512];
    if (fgets(linha, sizeof(linha), fp) == NULL || sscanf(linha, "%d", proximo_id) != 1) {
        fclose(fp);
        return 0;
    }

    *total_ativos = 0;
    *raiz_historico = NULL;

    while (fgets(linha, sizeof(linha), fp) != NULL) {
        Atendimento a ={0};
        char risco_buf[32] = {0}, status_buf[32] = {0};

        int lidos = sscanf(linha, "%d;%d;%99[^;];%19[^;];%127[^;];%31[^;];%31[^\n]",
                            &a.id_atendimento,
                            &a.id_paciente,
                            a.nome_paciente,
                            a.data_hora,
                            a.sintomas,
                            risco_buf,
                            status_buf);
        
        if (lidos == 7) {
            a.risco = atendimento_str_para_risco(risco_buf);
            a.status = atendimento_str_para_status(status_buf);

            if (a.status == STATUS_ATENDIDO) {
                *raiz_historico = abb_inserir(*raiz_historico, a);
            } else if (*total_ativos < MAX_ATENDIMENTOS) {
                ativos[*total_ativos] = a;
                (*total_ativos)++;
            }
        }
    }

    fclose(fp);
    return 1;
}

