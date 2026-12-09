#include <stdio.h>
#include <string.h>
#include "../include/ui.h"
#include "../include/estruturas.h"
#include "../include/paciente.h"

void ui_limparbuffer(void){
    int come_come;
    while((come_come = getchar()) != '\n' && come_come != EOF){
/* esse treco serve pra limpar as sujeiras antes de escanear, com essa variável come come assumindo esse valor e ele não ocupar espaço 
no buffer e não dar problema na hora de ler os inputs*/
    }
}

void menu(void){
int idade;
char doc[100];
char nome[100];
char continuar;

printf("Seja Bem-vindo\n");
printf("Deseja realizar um cadastro [s/n] ?");
scanf("%c" , &continuar );
    
ui_limpar_buffer();

if (continuar == 's' || continuar == 'S') {
    printf("Qual o nome do paciente ? \n");
    fgets(nome , sizeof(nome), stdin);
    /*stdin serve pra especificar que a entrada vem pelo teclado, sizeof(nome) é pro tamanho da leitura equivaler ao limite dele*/
    nome[strcspn(nome, "\n")] = '\0';
    /*isso funciona pra limpar a sujeira no fgets*/
    printf("Qual a idade do paciente ?");
    scanf("%d" , &idade);
    ui_limparbuffer();
    printf("CPF: ");
    fgets(doc ,sizeof(doc), stdin);
    doc[strcspn(doc, "\n")] = '\0';
    /*strcspn é uma função da <string.h> que conta quantos caracteres do começo de um texto*/
    }

}

