#include <stdio.h>
#include "../include/ui.h"
#include "../include/estruturas.h"

int main(void) {
    int opcao = -1;

    triagem_inicializar();

    do {
        opcao = ui_exibir_menu_principal();

        switch (opcao) {
            case 1:
                ui_fluxo_novo_cadastro();
                break;

            case 2: {
                int id_chamado = triagem_chamar_proximo();
                if (id_chamado != -1) {
                    printf("\nChamando paciente ID %d para atendimento!\n", id_chamado);
                } else {
                    printf("\nNenhum paciente aguardando na fila no momento.\n");
                }
                break;
            }

            case 3: {
                int id_finalizar = -1;
                printf("\nInforme o ID do paciente para finalizar atendimento: ");
                if (scanf("%d", &id_finalizar) != 1) {
                    id_finalizar = -1;
                }
                ui_limpar_buffer();

                if (triagem_finalizar_atendimento(id_finalizar) == 1) {
                    printf("Atendimento do paciente ID %d finalizado com sucesso!\n", id_finalizar);
                } else {
                    printf("Erro: ID %d inexistente ou paciente nao esta em atendimento.\n", id_finalizar);
                }
                break;
            }

            case 4:
                printf("\n--- Lista Geral de Pacientes ---\n");
                triagem_listar_todos();
                break;

            case 5:
                ui_fluxo_buscar_paciente();
                break;

            case 6:
                printf("\nTotal de pacientes aguardando na fila: %d\n", triagem_total_aguardando());
                break;
            
            case 7:
                printf("\n--- Histórico de Pacientes Atendidos ---\n");
                triagem_listar_historico_atendidos();
                break;

            case 0:
                printf("\nEncerrando o Sistema de Triagem Hospitalar. Ate logo!\n");
                break;
                
                default:
                printf("\nOpcao invalida! Escolha um numero entre 0 e 7.\n");
                break;
            }
        } while (opcao != 0);
        
    triagem_destruir();
    return 0;
}