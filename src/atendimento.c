#include <time.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "../include/atendimento.h"

typedef struct {
    const char *sintoma;
    NivelRisco risco;
} RegraIndividual;

typedef struct {
    const char *sintoma_a;
    const char *sintoma_b;
    NivelRisco risco_combinado;
} RegraCombinada;

static const RegraIndividual SINTOMAS_INDIVIDUAIS[] = {
    {"dor no peito", RISCO_VERMELHO},
    {"falta de ar", RISCO_VERMELHO},
    {"desmaio", RISCO_VERMELHO},
    {"febre", RISCO_AMARELO},
    {"fratura", RISCO_AMARELO},
    {"vomito persistente", RISCO_AMARELO},
    {"dor de cabeca", RISCO_VERDE},
    {"tosse", RISCO_VERDE},
    {"dor abdominal", RISCO_VERDE},
    {"troca de receita", RISCO_AZUL},
    {"retorno de exame", RISCO_AZUL},
};

static const RegraCombinada SINTOMAS_COMBINADOS[] = {
    {"febre", "dor de cabeca", RISCO_VERMELHO},
    {"febre", "falta de ar", RISCO_VERMELHO},
    {"dor abdominal", "vomito persistente", RISCO_VERMELHO},
    {"dor de cabeca", "vomito persistente", RISCO_VERMELHO},
    {"febre", "tosse", RISCO_AMARELO},
    {"febre", "dor abdominal", RISCO_AMARELO},
    {"tosse", "dor de cabeca", RISCO_AMARELO},
    {"fratura", "desmaio", RISCO_VERMELHO},
};

static const int TOTAL_INDIVIDUAIS = sizeof(SINTOMAS_INDIVIDUAIS) / sizeof(SINTOMAS_INDIVIDUAIS[0]);
static const int TOTAL_CRUZADAS = sizeof(SINTOMAS_COMBINADOS) / sizeof(SINTOMAS_COMBINADOS[0]);

static void normalizar_texto(const char origem[], char destino[], int tam_destino) {
    if (origem == NULL || destino == NULL || tam_destino <= 0) return;

    int i =0;
    while (origem[i] != '\0' && i < tam_destino - 1) {
        destino[i] = (char)tolower((unsigned char)origem[i]);
        i++;
    }
    destino[i] = '\0';
}

static int lista_contem(char lista[][TAM_SINTOMAS], int quantidade, const char alvo[]) {
    for (int i = 0; i < quantidade; i++) {
        if (strcmp(lista[i], alvo) == 0) {
            return 1;
        }
    }
    return 0;
}

void atendimento_obter_data_hora_atual(char destino[], int tam_destino) {
    if (destino == NULL || tam_destino <= 0) return;

    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);

    if (info == NULL) {
        destino[0] = '\0';
        return;
    }

    strftime(destino, (size_t)tam_destino, "%d/%m/%Y %H:%M", info);
}

void atendimento_exibir_resumo(const Atendimento *atendimento) {
    if (atendimento == NULL) return;

    printf("Atendimento #%d (Paciente #%d - %s)\n", atendimento->id_atendimento, atendimento->id_paciente, atendimento->nome_paciente);
    printf("Data/Hora: %s\n", atendimento->data_hora);
    printf("Sintomas: %s\n", atendimento->sintomas);
    printf("Risco: %s | Status: %s\n", atendimento_risco_para_str(atendimento->risco), atendimento_status_para_str(atendimento->status));
    printf("------------------------\n");
}

int atendimento_avaliar_sintoma(const char sintoma[]) {
    if (sintoma == NULL || sintoma[0] == '\0') return -1;

    char normalizado[TAM_SINTOMAS] = {0};
    normalizar_texto(sintoma, normalizado, TAM_SINTOMAS);

    for (int i = 0; i < TOTAL_INDIVIDUAIS; i++) {
        if (strcmp(normalizado, SINTOMAS_INDIVIDUAIS[i].sintoma) == 0) {
            return SINTOMAS_INDIVIDUAIS[i].risco;
        }
    }
    return -1;
}

int atendimento_mais_grave(NivelRisco r1, NivelRisco r2) {
    if (r1 < RISCO_VERMELHO || r1 > RISCO_AZUL || r2 < RISCO_VERMELHO || r2 > RISCO_AZUL) return -1;

    return (r1 < r2) ? r1 : r2;  
}

const char *atendimento_obter_sintoma_por_indice(int indice) {
    if (indice < 0 || indice >= TOTAL_INDIVIDUAIS) return NULL;

    return SINTOMAS_INDIVIDUAIS[indice].sintoma;
}

int atendimento_calcular_sintoma_cruzado(const char sintomas[][TAM_SINTOMAS], int qnt_sintomas, int idade) {
    if (sintomas == NULL || qnt_sintomas <= 0 || idade < 0 || idade > 130) return -1;
    
    char normalizados[10][TAM_SINTOMAS];
    int limite = (qnt_sintomas > 10) ? 10 : qnt_sintomas;
    int risco_atual = RISCO_AZUL;

    for (int i = 0; i < limite; i++) {
        normalizar_texto(sintomas[i], normalizados[i], TAM_SINTOMAS);
        int risco_local = atendimento_avaliar_sintoma(normalizados[i]);
        if (risco_local == -1) {
            return -1;
        }
        risco_atual = atendimento_mais_grave((NivelRisco) risco_atual, (NivelRisco) risco_local);
    }

    for (int i = 0; i < TOTAL_CRUZADAS; i++) {
        if (lista_contem(normalizados, limite, SINTOMAS_COMBINADOS[i].sintoma_a) && 
        lista_contem(normalizados, limite, SINTOMAS_COMBINADOS[i].sintoma_b)) {
            risco_atual = atendimento_mais_grave((NivelRisco) risco_atual, SINTOMAS_COMBINADOS[i].risco_combinado);
        }
    }

    if ((idade < 5 || idade >= 60) && risco_atual > RISCO_VERMELHO) {
        risco_atual--;
    }
    return risco_atual;
}

const char *atendimento_risco_para_str(NivelRisco risco) {
    switch (risco) {
        case RISCO_VERMELHO: return "Vermelho";
        case RISCO_AMARELO: return "Amarelo";
        case RISCO_VERDE: return "Verde";
        case RISCO_AZUL: return "Azul";
        default: return "Desconhecido";
    }
}

const char *atendimento_status_para_str(StatusAtendimento status) {
    switch (status) {
        case STATUS_AGUARDANDO: return "Aguardando";
        case STATUS_EM_ATENDIMENTO: return "Em Atendimento";
        case STATUS_ATENDIDO: return "Atendido";
        default: return "Desconhecido";
    }
}

NivelRisco atendimento_str_para_risco(const char str[]) {
    if (str == NULL) return RISCO_AZUL;
    if (strcmp(str, "Vermelho") == 0) return RISCO_VERMELHO;
    if (strcmp(str, "Amarelo") == 0) return RISCO_AMARELO;
    if (strcmp(str, "Verde") == 0) return RISCO_VERDE;
    return RISCO_AZUL;
}

StatusAtendimento atendimento_str_para_status(const char str[]) {
    if (str == NULL) return STATUS_AGUARDANDO;
    if (strcmp(str, "Em Atendimento") == 0) return STATUS_EM_ATENDIMENTO;
    if (strcmp(str, "Atendido") == 0)       return STATUS_ATENDIDO;
    return STATUS_AGUARDANDO;
}