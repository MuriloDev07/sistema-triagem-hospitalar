#include <stdio.h>
#include <string.h>
#include "../include/ui.h"
#include "../include/estruturas.h"
#include "../include/paciente.h"

void ui_limpar_buffer (void) {
    int lixeiro;
    while ((lixeiro = getchar()) != '\n' && lixeiro != EOF) {
        // Consome caracteres residuais até a quebra de linha ou fim de arquivo
    }
    }

int ui_exibir_menu_principal (void) {
    int opcao = -1;
    
    printf("\n========================================\n");
    printf("     SISTEMA DE TRIAGEM HOSPITALAR      \n");
    printf("========================================\n");
    printf("[1] Cadastrar novo paciente\n");
    printf("[2] Chamar proximo paciente (Prioridade)\n");
    printf("[3] Finalizar atendimento por ID\n");
    printf("[4] Listar todos os pacientes\n");
    printf("[5] Buscar paciente por ID\n");
    printf("[6] Consultar total aguardando na fila\n");
    printf("[7] Listar histórico de atendidos (ABB)\n");
    printf("[0] Sair do sistema\n");
    printf("----------------------------------------\n");
    printf("Escolha uma opcao: ");
    
    int resultado = scanf("%d", &opcao);
    if (resultado == EOF) {
        return 0; // Fim da entrada: encerra o programa de forma limpa
    }

    if (resultado != 1) {
        opcao = -1; // Entrada invalida: exibe "Opcao invalida!" e continua
    }

    ui_limpar_buffer();

    return opcao;
}

void ui_fluxo_novo_cadastro (void) {
    char nome[TAM_NOME]; /*esses dois tam tão no define*/
    char doc[TAM_DOC];
    int idade = -1, risco = 0;
    TipoDocumento tipo_doc = DOC_CPF; // (Cauã): adicionar opcao de escolha entre DOC_CPF e DOC_SUS
    
    printf("\n--- Novo Cadastro de Paciente ---\n");

    printf("Nome completo: ");
    if (fgets(nome, sizeof(nome), stdin) != NULL) {
        size_t pos = strcspn(nome, "\n");  /*conta quantos caracteres aparecem antes doq tu quer (nesse caso a quebra de linha0*/
        if (nome[pos] == '\n') {
            nome[pos] = '\0';
        } else {
            ui_limpar_buffer();
        }
    }

    printf("Idade do paciente:  ");
    if (scanf("%d", &idade) != 1) {
        idade = -1;
    }
    ui_limpar_buffer();

    printf("Documento (CPF ou Cartao SUS): ");
    if (fgets(doc, sizeof(doc), stdin) != NULL) {
        size_t pos = strcspn(doc, "\n");
        if (doc[pos] == '\n') {    /* muito curioso os documentos terem a mesma "complexidade" de um nome*/
            doc[pos] = '\0';
        } else {
            ui_limpar_buffer();
        }
    }

    printf("Nivel de Risco (1-Vermelho, 2-Amarelo, 3-Verde, 4-Azul): ");
    if (scanf("%d", &risco) != 1) {
        risco = 0;
    }
    ui_limpar_buffer();

    int id_gerado = triagem_cadastrar(nome, idade, tipo_doc, doc, risco); /* em estruturas*/
    if (id_gerado != -1) {
        printf("Paciente cadastrado com sucesso! ID gerado: %d\n", id_gerado);
    } else {

        printf("Erro: dados invalidos ou capacidade maxima (%d) atingida.\n", MAX_PACIENTES);
    }
}

void ui_fluxo_buscar_paciente (void) {
    int id = -1;
    Paciente encontrado = {0};

    printf("\n--- Buscar Paciente por ID ---\n");
    printf("Informe o ID do paciente: ");
    if (scanf("%d", &id) != 1) {
        id = -1;
    }
    ui_limpar_buffer();

    int indice = triagem_buscar_por_id(id, &encontrado); 
    if (indice != -1) {
        printf("Paciente encontrado! Posicao interna no registro: %d (ID: %d).\n", indice + 1, id);
        paciente_exibir_resumo(&encontrado);
    } else {
        printf("Paciente com ID %d nao encontrado.\n", id);
    }
}