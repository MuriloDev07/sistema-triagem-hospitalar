#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "paciente.h"
#include "atendimento.h"
#include "abb.h"

// Salva o estado atual dos pacientes em disco (retorna 1 se sucesso, 0 se erro)
int arquivo_salvar_pacientes(const char caminho[], const Paciente pacientes[], int total_pacientes, int proximo_id);

// Carrega os pacientes salvos anteriormente (retorna qtd de pacientes lidos ou -1 se erro)
int arquivo_carregar_pacientes(const char caminho[], Paciente pacientes[], int *total_pacientes, int *proximo_id);

// Salva o estado atual dos atendimentos em disco (retorna 1 se sucesso, 0 se erro)
int arquivo_salvar_atendimentos (const char caminho[], const Atendimento ativos[], int total_ativos, NoABB *raiz_historico, int proximo_id);

// Carrega os atendimentos salvos anteriormente (retorna qtd de atendimentos lidos ou -1 se erro)
int arquivo_carregar_atendimentos (const char caminho[], Atendimento ativos[], int *total_ativos, NoABB **raiz_historico, int *proximo_id);

#endif