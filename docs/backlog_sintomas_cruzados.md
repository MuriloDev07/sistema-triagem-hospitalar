# Especificação Técnica (Backlog Futuro): Triagem por Sintomas Cruzados

> **Status:** Em espera (Backlog pós-apresentação)  
> **Módulo Alvo:** `include/paciente.h`, `src/paciente.c` e `src/ui.c`  
> **Objetivo:** Evoluir o motor de triagem clínica para identificar combinações críticas de sintomas (escalonamento de gravidade), inspirando-se em modelos de correlação de sinais clínicos.

---

## 1. Motivação e Contexto

Atualmente, a triagem avalia cada sintoma de forma isolada e atribui ao paciente o maior nível de gravidade individual (`paciente_mais_grave`). No entanto, na prática clínica (Protocolo de Manchester), dois sintomas de gravidade moderada (`RISCO_AMARELO` ou `RISCO_VERDE`) ocorrendo simultaneamente podem indicar um quadro agudo que exige atendimento imediato (`RISCO_VERMELHO`).

---

## 2. Arquitetura Proposta

Para manter o baixo acoplamento, toda a inteligência de correlação permanece encapsulada em `src/paciente.c`. A camada de interface (`src/ui.c`) apenas coleta a lista de sintomas relatados e delega a avaliação final.

### 2.1. Estrutura de Dados Interna (`src/paciente.c`)

```c
typedef struct {
    const char *sintoma_a;
    const char *sintoma_b;
    NivelRisco risco_combinado;
    const char *alerta_clinico;
} RegraCombinacao;

static const RegraCombinacao TABELA_COMBINACOES[] = {
    {
        "febre", "tontura",
        RISCO_VERMELHO,
        "Alerta: Suspeita de quadro infeccioso grave ou desidratacao severa."
    },
    {
        "acidentes", "tontura",
        RISCO_VERMELHO,
        "Alerta: Risco de traumatismo craniano ou hemorragia interna."
    },
    {
        "nausea", "fraqueza",
        RISCO_AMARELO,
        "Alerta: Quadro sistemico agudo requer avaliacao prioritaria."
    }
};

static const int TOTAL_COMBINACOES = (int)(sizeof(TABELA_COMBINACOES) / sizeof(TABELA_COMBINACOES[0]));
```

---

## 3. Contrato Público (`include/paciente.h`)

```c
#define MAX_SINTOMAS_PACIENTE 10
#define TAM_STR_SINTOMA 64

/**
 * Avalia um conjunto de sintomas informados para o mesmo paciente.
 * Calcula o maior risco individual e verifica regras de cruzamento (pares).
 *
 * @param sintomas Matriz de strings contendo os sintomas relatados.
 * @param total_informados Quantidade de sintomas válidos na matriz.
 * @param alerta_out Ponteiro opcional para receber a mensagem de alerta clínico (NULL se não houver cruzamento).
 * @return NivelRisco final consolidado.
 */
NivelRisco paciente_avaliar_conjunto_sintomas(
    const char sintomas[][TAM_STR_SINTOMA],
    int total_informados,
    const char **alerta_out
);
```

---

## 4. Lógica de Implementação (`src/paciente.c`)

```c
static int contem_sintoma(const char lista_normalizada[][TAM_STR_SINTOMA], int total, const char *alvo) {
    for (int i = 0; i < total; i++) {
        if (strcmp(lista_normalizada[i], alvo) == 0) {
            return 1;
        }
    }
    return 0;
}

NivelRisco paciente_avaliar_conjunto_sintomas(
    const char sintomas[][TAM_STR_SINTOMA],
    int total_informados,
    const char **alerta_out
) {
    if (alerta_out != NULL) {
        *alerta_out = NULL;
    }

    if (sintomas == NULL || total_informados <= 0) {
        return RISCO_AZUL;
    }

    char normalizados[MAX_SINTOMAS_PACIENTE][TAM_STR_SINTOMA];
    int limite = (total_informados > MAX_SINTOMAS_PACIENTE) ? MAX_SINTOMAS_PACIENTE : total_informados;
    NivelRisco risco_final = RISCO_AZUL;

    // Passo 1: Normaliza entradas e calcula o maior risco individual
    for (int i = 0; i < limite; i++) {
        normalizar_minusculas(sintomas[i], normalizados[i], TAM_STR_SINTOMA);
        int encontrado = 0;
        NivelRisco risco_item = paciente_avaliar_sintoma(normalizados[i], &encontrado);
        if (encontrado) {
            risco_final = paciente_mais_grave(risco_final, risco_item);
        }
    }

    // Passo 2: Verifica combinações críticas (sintomas cruzados)
    for (int i = 0; i < TOTAL_COMBINACOES; i++) {
        if (contem_sintoma(normalizados, limite, TABELA_COMBINACOES[i].sintoma_a) &&
            contem_sintoma(normalizados, limite, TABELA_COMBINACOES[i].sintoma_b)) {

            if (TABELA_COMBINACOES[i].risco_combinado < risco_final) {
                risco_final = TABELA_COMBINACOES[i].risco_combinado;
                if (alerta_out != NULL) {
                    *alerta_out = TABELA_COMBINACOES[i].alerta_clinico;
                }
            }
        }
    }

    return risco_final;
}
```

---

## 5. Impacto na Interface (`src/ui.c`)

Quando esta funcionalidade for ativada:
1. O loop de coleta em `ui.c` armazenará cada sintoma válido em `char sintomas_coletados[MAX_SINTOMAS_PACIENTE][TAM_STR_SINTOMA]`.
2. Ao encerrar a digitação (`ENTER`), chamará `paciente_avaliar_conjunto_sintomas(sintomas_coletados, qtd, &alerta)`.
3. Se `alerta != NULL`, exibirá a justificativa clínica em destaque antes de confirmar o cadastro.