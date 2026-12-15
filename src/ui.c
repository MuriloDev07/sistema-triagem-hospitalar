#include <stdio.h>
#include <string.h>
#include "../include/ui.h"
#include "../include/estruturas.h"
#include "../include/paciente.h"
#include "../include/atendimento.h"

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
    printf("[2] Abrir novo atendimento (Triagem)\n");
    printf("[3] Chamar proximo atendimento (Prioridade)\n");
    printf("[4] Finalizar atendimento por ID\n");
    printf("[5] Listar todos os pacientes\n");
    printf("[6] Buscar paciente por ID\n");
    printf("[7] Listar atendimentos ativos (Fila / Em atendimento)\n");
    printf("[8] Consultar total aguardando na fila\n");
    printf("[9] Listar histórico de atendimentos (ABB)\n");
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
    int idade = -1, opcao_doc = 0;
    TipoDocumento tipo_doc = DOC_CPF;
    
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

    printf("Tipo de Documento\n");
    printf("[1] CPF ou [2] Cartao do SUS: ");
    if (scanf("%d", &opcao_doc) != 1) {
        opcao_doc = 0;
    }
    ui_limpar_buffer();
    
    if (opcao_doc == 1 || opcao_doc == 2) {
        tipo_doc = (opcao_doc == 2) ? DOC_SUS : DOC_CPF;
    } else {
        printf("Erro: Tipo de documento invalido");
        return;
    }

    printf("Documento: ");
    if (fgets(doc, sizeof(doc), stdin) != NULL) {
        size_t pos = strcspn(doc, "\n");
        if (doc[pos] == '\n') {    /* muito curioso os documentos terem a mesma "complexidade" de um nome*/
            doc[pos] = '\0';
        } else {
            ui_limpar_buffer();
        }
    }

    int id_gerado = triagem_cadastrar(nome, idade, tipo_doc, doc); /* em estruturas*/
    if (id_gerado != -1) {
        printf("Paciente cadastrado com sucesso! ID gerado: %d\n", id_gerado);
    } else {

        printf("Erro: dados invalidos ou capacidade maxima (%d) atingida.\n", MAX_PACIENTES);
    }
}

void ui_fluxo_abrir_atendimento (void) {
    int id_paciente = -1;
    Paciente p = {0};

    printf("\n--- Abrir Novo Atendimento ---\n");
    printf("Informe o ID do paciente: ");
    if (scanf("%d", &id_paciente) != 1) id_paciente = -1;
    ui_limpar_buffer();

    if (triagem_buscar_por_id(id_paciente, &p) == -1) {
        printf("Erro: Paciente ID %d nao encontrado.\n", id_paciente);
        return;
    }

    printf("Sintomas cadastrados:\n");
    for (int i = 0; atendimento_obter_sintoma_por_indice(i) != NULL; i++) {
        printf("  - %s\n", atendimento_obter_sintoma_por_indice(i));
    }

    char lista[10][TAM_SINTOMAS];
    char resumo[TAM_SINTOMAS] = "";
    char entrada[TAM_SINTOMAS];
    int quantidade = 0;

    printf("\nDigite os sintoma um por linha (ou 'fim' para concluir):\n");
    printf("Sintoma 1: ");
    if (fgets(entrada, sizeof(entrada), stdin) != NULL) {
        entrada[strcspn(entrada, "\n")] = '\0';
    } else {
        entrada[0] = '\0';
    }

    while (quantidade < 10 && entrada[0] != '\0' && strcmp(entrada, "fim") != 0) {
        // Valida se o sintoma existe na base de dados antes de aceitar
        if (atendimento_avaliar_sintoma(entrada) == -1) {
            printf(" Aviso: '%s' nao reconhecido no catalogo. Tente novamente.\n", entrada);
        } else {
            strncpy(lista[quantidade], entrada, TAM_SINTOMAS - 1);
            lista[quantidade][TAM_SINTOMAS - 1] = '\0';

            // Concatena no resumo único separado por ", "
            if (quantidade > 0) {
                strncat(resumo, ", ", sizeof(resumo) - strlen(resumo) - 1);
            }
            strncat(resumo, entrada, sizeof(resumo) - strlen(resumo) - 1);
            quantidade++;
        }

        if (quantidade < 10) {
            printf("Sintoma %d (ou 'fim'): ", quantidade + 1);
            if (fgets(entrada, sizeof(entrada), stdin) != NULL) {
                entrada[strcspn(entrada, "\n")] = '\0';
            } else {
                entrada[0] = '\0';
            }
        }
    }

    if (quantidade == 0) {
        printf("Operacao cancelada: nenhum sintoma valido informado.\n");
        return;
    }

    int risco = atendimento_calcular_sintoma_cruzado(lista, quantidade, p.idade);
    int id_atendimento = triagem_abrir_atendimento(id_paciente, resumo, (NivelRisco) risco);

    if (id_atendimento != -1) {
        printf("Atendimento #%d aberto com sucesso! Risco calculado: %d\n", id_atendimento, risco);
    } else {
        printf("Erro ao abrir atendimento (capacidade maxima atingida).\n");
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