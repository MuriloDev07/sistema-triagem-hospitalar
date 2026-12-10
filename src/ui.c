#include <stdio.h>
#include <string.h>
#include "../include/ui.h"
#include "../include/estruturas.h"
#include "../include/paciente.h"

void ui_limpar_buffer (void) {
    int lixeiro;
    while ((lixeiro = getchar()) != '\n' && lixeiro != EOF) {
        /*o lixeiro serve pra "comer" o lixo que estiver no buffer, evitnado problemas de leitura*/
    }
    }



int verificar_risco(void){

    typedef struct{
    char ocorrencias[30];
    int peso;
    } sintoma;

sintoma sintomas[] = {
    {"febre", 2},
    {"tosse", 4},
    {"nausea", 3},
    {"tontura", 2},
    {"fraqueza", 3},
    {"escoriacoes", 3},
    {"acidentes", 2},
    {"lesoes leves", 3},
    {"lesoes graves", 1}
};
int sintoma_foi_encontrado = 0; /*igualei a 0 pela questão de controle, com 0 sendo falso, e com 1(verdadeiro) quando ele achar um sintoma válido*/
int numero_de_sintomas = sizeof(sintomas) / sizeof(sintomas[0]); /*isso aq é pra saber quantos sintomas tem para o for percorrer depois*/
int menor_gravidade = 5; /* 5 pq ainda nao tem nada, e vai de 1 a 4*/
char ocorrencias[30];
while(1){
    printf("Digite o(s) sintoma(s) (ENTER encerra): ");
    if (fgets(ocorrencias, sizeof(ocorrencias), stdin) == NULL) {
    return 0;
}

    ocorrencias[strcspn(ocorrencias, "\n")] = '\0'; /* quebra de linha vira o fim de uma string e isso a seguir vai servir pra fechar o while*/

   if (strlen(ocorrencias) == 0) {

    if (sintoma_foi_encontrado) {
        break;
    }

    char resposta;

    printf("Nenhuma ocorrencia valida. Tentar novamente [s/n]: ");
    scanf(" %c", &resposta);
    ui_limpar_buffer();

    if (resposta == 's' || resposta == 'S') {
        sintoma_foi_encontrado = 0;
        menor_gravidade = 5;
        continue;
    }

    return 0;
}

    int sintomas_encontrados = 0;
    for(int  i = 0; i < numero_de_sintomas; i++){
        if (strcmp(ocorrencias, sintomas[i].ocorrencias) == 0) {

                printf("Sintoma: %s | Peso: %d\n",
                       sintomas[i].ocorrencias, sintomas[i].peso);

                if (sintomas[i].peso < menor_gravidade) {
                    menor_gravidade = sintomas[i].peso; /* o nível de urgencia vai assumir o valor do maior peso dentre os itens listado*/
                }

                sintomas_encontrados = 1;
                sintoma_foi_encontrado = 1;
                break;
            
            }
        }
        if (sintomas_encontrados == 0){
            printf("A ocorrencia nao foi encontrada \n");
        }
                        /* desistiu */
        
            
            
        
        }
        return sintoma_foi_encontrado ? menor_gravidade : 0; /*essa pouca vergonha é tipo um mini if else, entao se o sintoma foi encontrado 
        e verdadeiro ent ele retorna a menor gravidade caso nao ele retorna 0*/
    }
        
        
        
    
int urgencia(void){
int risco = verificar_risco();
if (risco == 0) {
    printf("Nenhum sintoma informado.\n");
}
else if (risco == RISCO_VERMELHO) {
    printf("Emergencia!\n");
}
else if (risco == RISCO_AMARELO) {
    printf("Urgente!\n");
}
else if (risco == RISCO_VERDE) {
    printf("Pouco urgente!\n");
}
else if (risco == RISCO_AZUL) {
    printf("Nao urgente!\n");
}
return risco;
}


int ui_exibir_menu(void) {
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
    printf("[0] Sair do sistema\n");
    printf("----------------------------------------\n");
    printf("Escolha uma opcao: ");

    int leitura = scanf("%d", &opcao);


    if (leitura == EOF) {
        return 0; // Fim da entrada: encerra o programa de forma limpa
    }

    if (leitura != 1) {
        opcao = -1; // Entrada invalida: exibe "Opcao invalida!" e continua
    }

    ui_limpar_buffer();

    return opcao;
}

void ui_fluxo_novo_cadastro (void) {
    char nome[TAM_NOME]; /*esses dois tam tão no define*/
    char doc[TAM_DOC];
    int idade = -1;
    int nivel_risco = 0;

do{
    printf("\n--- Novo Cadastro de Paciente ---\n");

    printf("Nome completo: ");
    if (fgets(nome, sizeof(nome), stdin) != NULL) {
        size_t pos = strcspn(nome, "\n");  /*conta quantos caracteres aparecem antes doq tu quer (nesse caso a quebra de linha0*/
        if (nome[pos] == '\n') {
            nome[pos] = '\0';
        } else {
            ui_limpar_buffer();
        }
        if (nome[0] == '\0') {
            printf("Nome invalido: nao pode ficar vazio\n");
         }
    }
}
while(nome[0] == '\0');
    
do{
    printf("Idade do paciente:  ");
    if (scanf("%d", &idade) != 1) {
        idade = -1;
    }
    ui_limpar_buffer();
    if (idade < 0 || idade > 130){
        printf("Idade invalida\n");
      }
    }
while (idade < 0 || idade > 130);

do{
    printf("Documento (CPF ou Cartao SUS): ");
    if (fgets(doc, sizeof(doc), stdin) != NULL) {
        size_t pos = strcspn(doc, "\n");
        if (doc[pos] == '\n') {    /* muito curioso os documentos terem a mesma "complexidade" de um nome*/
            doc[pos] = '\0';
        } else {
            ui_limpar_buffer();
        }
        if (doc[0] == '\0') {
            printf("Documento invalido: nao pode ficar vazio\n");
    }
}
}
while(doc[0] == '\0');

   
    printf("Analisando o risco do paciente");
    printf("Nivel de Risco (1-Vermelho, 2-Amarelo, 3-Verde, 4-Azul)\n");
    nivel_risco = urgencia();
    printf("Valor do nivel de Risco: %d ", nivel_risco);
    if (nivel_risco == 0) {
    printf("Cadastro cancelado.\n");
    return;
}
    

    int id_gerado = triagem_cadastrar(nome, idade, doc, nivel_risco); /* em estruturas*/
    if (id_gerado != -1) {
        printf("Paciente cadastrado com sucesso! ID gerado: %d\n", id_gerado);
    } else {

        printf("Erro: dados invalidos ou capacidade maxima (%d) atingida.\n", MAX_PACIENTES);
    }
}

void ui_fluxo_buscar_paciente (void) {
    int id = -1;

    printf("\n--- Buscar Paciente por ID ---\n");
    printf("Informe o ID do paciente: ");
    if (scanf("%d", &id) != 1) {
        id = -1;
    }
    ui_limpar_buffer();

    int indice = triagem_buscar_por_id(id);
    if (indice != -1) {
        printf("Paciente encontrado! Posicao interna no registro: %d (ID: %d).\n", indice + 1, id);
    } else {
        printf("Paciente com ID %d nao encontrado.\n", id);
    }
}