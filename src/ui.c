#include <stdio.h>
#include <string.h>
#include <ctype.h>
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
    printf("[10] Desfazer ultima acao (Pilha)\n");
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

// --- Funções Auxiliares --- 
static void ui_remover_espacos (char str[]) {
    if (str == NULL) return;
    
    size_t inicio = 0;
    while (str[inicio] != '\0' && isspace((unsigned char)str[inicio])) {
        inicio++;
    }

    size_t len = strlen(str + inicio);
    memmove(str, str + inicio, len + 1);

    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

static int ui_ler_entrada (char destino[], int tamanho) {
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }
    size_t pos = strcspn(destino, "\n");
    if (destino[pos] == '\n') {
        destino[pos] = '\0';
    } else {
        ui_limpar_buffer();
    }

    ui_remover_espacos(destino);
    return 1;
}


static int ui_entrada_valida (const char str[], size_t min_len) {
    if (str == NULL) return 0;
    if (strlen(str) < min_len) return 0;
    if (strchr(str, ';') != NULL) return 0;

    return 1;
}

void ui_fluxo_novo_cadastro (void) {
    char nome[TAM_NOME]; /*esses dois tam tão no define*/
    char doc[TAM_DOC];
    int idade = -1, opcao_doc = 0;
    TipoDocumento tipo_doc = DOC_CPF;
    
    printf("\n--- Novo Cadastro de Paciente ---\n");
    
    do {
        printf("Nome completo: ");
        if (ui_ler_entrada(nome, sizeof(nome)) == 0) return;
        if (!ui_entrada_valida(nome, 3)) {
            printf("Erro: Nome invalido (minimo 3 caracteres e sem ';'). Tente novamente.\n");
        }
    } while (!ui_entrada_valida(nome, 3));
    
    do {
        printf("Idade do paciente: ");
        int lido = scanf("%d", &idade);
        if (lido == EOF) return;
        if (lido != 1) {
            idade = -1;
        }
        ui_limpar_buffer();
        
        if (idade < 0 || idade > 130) {
            printf("Erro: Idade invalida. Informe um valor entre 0 e 130.\n");
        }
    } while (idade < 0 || idade > 130);

    do {
        printf("Tipo de Documento ([1] CPF ou [2] Cartao do SUS): ");
        int lido = scanf("%d", &opcao_doc);
        if (lido == EOF) return;
        if (lido != 1) {
            opcao_doc = 0;
        }
        ui_limpar_buffer();

        if (opcao_doc != 1 && opcao_doc != 2) {
            printf("Erro: Opcao invalida. Digite 1 para CPF ou 2 para Cartao do SUS.\n");
        }
    } while (opcao_doc != 1 && opcao_doc != 2);
    
    tipo_doc = (opcao_doc == 2) ? DOC_SUS : DOC_CPF;
    
    size_t min_doc = (tipo_doc == DOC_CPF) ? 11 : 15;
    do {
        printf("Documento (min. %zu caracteres): ", min_doc);
        if (ui_ler_entrada(doc, sizeof(doc)) == 0) return;
        
        if (!ui_entrada_valida(doc, min_doc)) {
            printf("Erro: Documento invalido (minimo %zu caracteres e sem ';'). Tente novamente.\n", min_doc);
        }
    } while (!ui_entrada_valida(doc, min_doc));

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
    if (ui_ler_entrada(entrada, sizeof(entrada)) == 0) {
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
            if (ui_ler_entrada(entrada, sizeof(entrada)) == 0) {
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
        printf("Atendimento #%d aberto com sucesso! Risco calculado: %s\n", id_atendimento, atendimento_risco_para_str((NivelRisco)risco));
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