#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include "paciente.h"
#include "atendimento.h"
#include "abb.h"

// Inicializa estruturas e contadores do sistema
void triagem_inicializar(void);

// --- Domínio Cadastral (Paciente) ---
int triagem_cadastrar(const char nome[], int idade, TipoDocumento tipo_doc, const char doc[]);
int triagem_buscar_por_id(int id, Paciente *destino);
void triagem_listar_pacientes(void);
int triagem_total_cadastrados(void);

// --- Domínio Operacional (Atendimento + ABB de Histórico) ---
int triagem_abrir_atendimento (int id, const char sintomas[], NivelRisco risco);
int triagem_chamar_proximo(void);
int triagem_finalizar_atendimento(int id);
void triagem_listar_atendimentos_ativos (void);
int triagem_total_aguardando(void);
void triagem_listar_historico_atendidos(void);
int triagem_desfazer_ultima_acao(void);

// --- Pontes de Persistência em Disco ---
int triagem_salvar_estado(const char caminho_pacientes[], const char caminho_atendidos[]);
int triagem_carregar_estado(const char caminho_pacientes[], const char caminho_atendidos[]);

// Libera toda a memória dinâmica alocada
void triagem_destruir(void);

#endif