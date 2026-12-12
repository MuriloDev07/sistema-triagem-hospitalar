#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include "paciente.h"

// Inicializa os vetores e contadores da triagem
void triagem_inicializar(void);

// Cadastra um novo paciente com documento tipado (CPF ou SUS).
int triagem_cadastrar(const char nome[], int idade, TipoDocumento tipo_doc, const char doc[], NivelRisco risco);

// Seleciona o paciente aguardando de maior gravidade (menor valor de NivelRisco) e desempate por ordem de chegada.
int triagem_chamar_proximo(void);

// Finaliza o atendimento de um paciente pelo ID (retorna 1 se sucesso, -1 se não encontrado)
int triagem_finalizar_atendimento(int id);

// Busca a posição de um paciente no vetor pelo ID (retorna índice ou -1 se não existir)
int triagem_buscar_por_id(int id, Paciente *destino);

// Lista todos os pacientes cadastrados no momento
void triagem_listar_todos(void);

// Retorna a quantidade atual de pacientes aguardando
int triagem_total_aguardando(void);

// Retorna o total geral de pacientes registrados no vetor (para controle da UI).
int triagem_total_cadastrados(void);

// Listar histórico dos pacientes atendidos
void triagem_listar_historico_atendidos(void);

// Pontes de integração com o módulo de persistência (src/arquivo.c)
int triagem_salvar_estado(const char caminho[]);
int triagem_carregar_estado(const char caminho[]);

void triagem_destruir(void);

#endif