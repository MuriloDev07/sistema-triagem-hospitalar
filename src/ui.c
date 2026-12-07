#include "../include/ui.h"
#include <stdio.h>
#include <string.h>

void ui_limparbuffer(void){
    int come_come;
    while((come_come = getchar()) != '\n' && come_come != EOF){
/* esse treco serve pra limpar as sujeiras antes de escanear, com essa variável come come assumindo esse valor e ele não ocupar espaço 
no buffer e não dar problema na hora de ler os inputs*/
    }
}

void menu(void){
int idade;
int CPF;
char nome[100];
int id;
char continuar;
printf("Seja Bem-vindo\n");
printf("Deseja realizar um cadastro [s/n] ?");
scanf("%c" , &continuar );
if(continuar == 's' || continuar == 'S'){
    printf("Qual o nome do paciente ? \n");

}

}