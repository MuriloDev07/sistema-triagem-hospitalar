# Arquitetura do Sistema de Triagem Hospitalar

## 1. Visão Geral e Problema Resolvido

Este documento descreve a arquitetura de software do **Sistema de Triagem e Atendimento Hospitalar**, desenvolvido em linguagem C (padrão C11) para a Unidade II das disciplinas de **Linguagem de Programação I** e **Laboratório de Programação I** (UEPB - 2026/2).

O sistema resolve o problema da organização de fluxos de urgência em unidades de pronto-atendimento, inspirando-se no **Protocolo de Manchester**. Em vez de atender pacientes apenas por ordem de chegada, o sistema classifica a gravidade a partir dos sintomas relatados, prioriza casos críticos sem perder o histórico de atendimento e garante rastreabilidade e segurança nas operações.

---

## 2. Estratégia de Evolução Incremental (Fases)

Para alinhar o desenvolvimento em equipe ao cronograma de conteúdos da disciplina e evitar bloqueios técnicos no início do projeto, a arquitetura foi desenhada sob o princípio de **Separação entre Interface (`.h`) e Implementação (`.c`)**:

* **Fase 1 — MVP Estático (`v1.0.0-mvp` — Concluída):** Implementação funcional do fluxo completo utilizando vetores estáticos paralelos, programação modular e interface CLI validada com Valgrind.
* **Fase 2 — Modelagem Avançada e Persistência (Em Andamento):** Refatoração do núcleo para `structs` (`Paciente`), `enums` (`NivelRisco`, `StatusPaciente`, `TipoDocumento`) e `unions` (`DocumentoPaciente`), implementação das fachadas de persistência (`triagem_salvar_estado` / `triagem_carregar_estado`), classificação clínica por sintomas e gravação/leitura em disco (`data/`).
* **Fase 3 — Estruturas Dinâmicas e Ponteiros (Próxima Etapa):** Substituição interna dos vetores estáticos em `estruturas.c` por alocação dinâmica (`malloc`/`free`) e estruturas clássicas (Fila de Prioridade, Pilha de Histórico, Lista Encadeada e Árvore Binária de Busca), mantendo inalterada a interface consumida pelo `main.c` e `ui.c`.

---

## 3. Estrutura de Diretórios e Módulos

```text
sistema-triagem-hospitalar/
├── .github/workflows/     # Pipeline de CI (compilação limpa + Valgrind)
├── include/               # Contratos públicos (.h) — assinaturas e constantes
│   ├── paciente.h         # Tipos de domínio, validação, avaliação de sintomas e resumo
│   ├── estruturas.h       # Gerenciamento de memória, fluxo da triagem e fachadas de I/O
│   ├── arquivo.h          # Contrato de persistência e recuperação de dados em disco
│   └── ui.h               # Interface de linha de comando (CLI) e leitura segura
├── src/                   # Implementações privadas (.c)
│   ├── main.c             # Orquestrador do ciclo de vida da aplicação
│   ├── paciente.c
│   ├── estruturas.c
│   ├── arquivo.c
│   └── ui.c
├── data/                  # Diretório de armazenamento local (.dat / .txt)
├── docs/                  # Documentação arquitetural e diagramas
├── Makefile               # Automação de build, execução e análise de memória
└── Dockerfile             # Ambiente padronizado (GCC 13 + Make)
```

---

## 4. Responsabilidade dos Módulos e Fluxo de Dependências

O acoplamento entre os módulos segue uma hierarquia unidirecional para evitar dependências circulares:

```text
   [ main.c ]
       │
       ├──► [ ui.h / ui.c ] ──────────────────────┐
       │         │                                ▼
       │         └─────────────────────► [ estruturas.h / .c ]
       │                                          │
       │         ┌────────────────────────────────┤
       │         ▼                                ▼
       └──► [ arquivo.h / .c ] ────────► [ paciente.h / .c ]
```

### Detalhamento por Camada

1. **Camada de Domínio (`paciente.h` / `paciente.c`)**
   * **Papel:** Define os tipos compostos da aplicação (`NivelRisco`, `StatusPaciente`, `TipoDocumento`, `DocumentoPaciente` como `union` e `Paciente` como `struct`), validação estrutural de dados (`paciente_validar_dados`), formatação de saída individual (`paciente_exibir_resumo`) e o motor de classificação clínica por sintomas (`paciente_avaliar_sintoma` e `paciente_mais_grave`), sem dependências de entrada/saída de terminal.

2. **Camada de Estruturas e Regras de Negócio (`estruturas.h` / `estruturas.c`)**
   * **Papel:** Encapsula o estado interno (`static`) e as regras de movimentação de pacientes (cadastro, busca por ID, chamada por prioridade, finalização e pontes de persistência `triagem_salvar_estado` / `triagem_carregar_estado`).
   * **Mapeamento das Estruturas de Dados (Fase 3):**
     * **Fila de Prioridade Dinâmica:** Ordem de chegada dentro de cada nível de urgência (FIFO por risco).
     * **Pilha (LIFO) Dinâmica:** Histórico de ações recentes para operação de *Desfazer (Undo)* na triagem.
     * **Lista Encadeada Dinâmica:** Controle de pacientes em atendimento / leitos de observação.
     * **Árvore Binária de Busca (ABB):** Indexação por ID para consulta rápida ($O(\log n)$) de prontuários já atendidos, com liberação completa via `triagem_destruir()`.

3. **Camada de Persistência (`arquivo.h` / `arquivo.c`)**
   * **Papel:** Isola operações de entrada e saída em disco (`fopen`, `fprintf`/`fscanf`), recebendo explicitamente os dados do núcleo via fachada (`estruturas.c`) para preservar o encapsulamento e restaurar registros na pasta `data/`.

4. **Camada de Interface (`ui.h` / `ui.c`)**
   * **Papel:** Gerencia menus, leitura segura do teclado (`fgets`, limpeza de buffer e tratamento de `EOF`), coleta interativa de sintomas e exibição de mensagens ao operador. Comunica-se exclusivamente por meio das funções públicas de `estruturas.h` e `paciente.h`.

5. **Ponto de Entrada (`main.c`)**
   * **Papel:** Inicializa o sistema (`triagem_inicializar`), carrega dados prévios do disco, mantém o laço principal de controle de opções e garante o salvamento e a liberação integral da memória alocada antes do encerramento.

---

## 5. Fluxo de Trabalho da Equipe (Git & Padrões)

Para garantir estabilidade durante o desenvolvimento paralelo:

* **Proteção da `main`:** Nenhum commit direto é realizado na branch principal. Toda alteração entra via **Pull Request (PR)** após aprovação na pipeline de CI (GitHub Actions com `gcc -Wall -Wextra -std=c11` e Valgrind).
* **Nomenclatura de Branches:**
  * `feature/<modulo-ou-tarefa>` (ex: `feature/classificacao-sintomas`, `feature/pilha-historico`)
  * `refactor/<modulo-ou-tarefa>` (ex: `refactor/tipos-compostos`)
  * `fix/<descricao-curta>` (ex: `fix/buffer-leitura-nome`)
  * `docs/<assunto>` (ex: `docs/atualiza-arquitetura`)
* **Padrão de Código e Qualidade:**
  * Compilação obrigatória sem warnings sob `-Wall -Wextra -std=c11`.
  * Nomes de funções prefixados pelo módulo (`triagem_`, `paciente_`, `ui_`, `arquivo_`) para evitar colisões no linker.
  * Toda alocação dinâmica (`malloc`/`calloc`) na Fase 3 deve possuir liberação correspondente (`free`) validada via `make memcheck` (Valgrind).