#include <stdio.h>
#include "../include/ui.h"
#include "../include/estruturas.h"

int main(void) {
    int opcao = -1;

    triagem_inicializar();
    triagem_carregar_estado("data/pacientes.txt", "data/atendimentos.txt");

    do {
        opcao = ui_exibir_menu_principal();

        switch (opcao) {
            case 1:
                ui_fluxo_novo_cadastro();
                break;

            case 2: {
                ui_fluxo_abrir_atendimento();
                break;
            }

            case 3: {
                int id_chamado = triagem_chamar_proximo();
                if (id_chamado != -1) {
                    printf("\nChamando atendimento ID %d!\n", id_chamado);
                } else {
                    printf("\nNenhum paciente aguardando na fila no momento.\n");
                }
                break;
            }

            case 4: {
                int id_finalizar = -1;
                printf("\nInforme o ID do atendimento para finalizar atendimento: ");
                if (scanf("%d", &id_finalizar) != 1) {
                    id_finalizar = -1;
                }
                ui_limpar_buffer();

                if (triagem_finalizar_atendimento(id_finalizar) == 1) {
                    printf("Atendimento ID %d finalizado com sucesso!\n", id_finalizar);
                } else {
                    printf("Erro: ID %d inexistente ou paciente nao esta em atendimento.\n", id_finalizar);
                }
                break;
            }

            case 5:
                printf("\n--- Lista Geral de Pacientes ---\n");
                triagem_listar_pacientes();
                break;

            case 6:
                ui_fluxo_buscar_paciente();
                break;
            
            case 7: {
                triagem_listar_atendimentos_ativos();
                break;
            }

            case 8:
                printf("\nTotal de pacientes aguardando na fila: %d\n", triagem_total_aguardando());
                break;
            
            case 9:
                printf("\n--- Histórico de Atendimentos Concluidos ---\n");
                triagem_listar_historico_atendidos();
                break;

            case 10: {
                int id_desfeito = triagem_desfazer_ultima_acao();
                if (id_desfeito != -1) {
                    printf("\nUltima operacao do atendimento #%d desfeita com sucesso!\n", id_desfeito);
                } else {
                    printf("\nNenhuma operacao recente disponivel para desfazer.\n");
                }
                break;
            }

            case 0:
                printf("\nEncerrando o Sistema de Triagem Hospitalar. Ate logo!\n");
                triagem_salvar_estado("data/pacientes.txt", "data/atendimentos.txt");
                break;
                
                default:
                printf("\nOpcao invalida! Escolha um numero entre 0 e 10.\n");
                break;
            }
        } while (opcao != 0);
        
    triagem_destruir();
    return 0;
}