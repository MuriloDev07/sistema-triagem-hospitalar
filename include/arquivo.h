#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "paciente.h"
#include "estruturas.h"

// Salva o estado atual da triagem em disco (retorna 1 se sucesso, 0 se erro)
int arquivo_salvar_dados(const char caminho_arquivo[], const Paciente pacientes[], int total_pacientes, int proximo_id);

// Carrega os dados salvos anteriormente (retorna qtd de registros lidos ou -1 se erro)
int arquivo_carregar_dados(const char caminho_arquivo[], Paciente pacientes[], int *total_pacientes, int *proximo_id);

#endif