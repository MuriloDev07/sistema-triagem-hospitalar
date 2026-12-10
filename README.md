# Sistema de Triagem e Atendimento Hospitalar (CLI)

Sistema de gerenciamento de triagem e atendimento médico de urgência desenvolvido em **Linguagem C (C11)** para a Unidade II das disciplinas de **Linguagem de Programação I** e **Laboratório de Programação I** (Ciência da Computação — UEPB).

O projeto simula um fluxo de pronto-atendimento baseado no **Protocolo de Manchester**, classificando automaticamente a gravidade a partir dos sintomas relatados e priorizando casos críticos sem perder a rastreabilidade, o histórico de atendimento e a integridade dos dados.

## 📌 Status de Evolução (Roadmap)

* [x] **Fase 1 (`v1.0.0-mvp`):** Núcleo estático, fila de prioridade por risco e interface CLI completa.
* [ ] **Fase 2 (Em andamento):** Refatoração para tipos compostos (`struct`, `enum`, `union`), classificação clínica por sintomas e persistência em disco (`data/`).
* [ ] **Fase 3 (Planejada):** Estruturas de dados dinâmicas (`malloc`/`free`) — Fila de Prioridade, Pilha de Histórico (*Undo*), Lista Encadeada e Árvore Binária de Busca (ABB).

## 🎯 Funcionalidades e Arquitetura

O sistema foi projetado de forma modular (`include/` e `src/`) com separação estrita entre contratos públicos e implementação encapsulada:

* **Classificação de Risco Assistida:** Avaliação automática de gravidade com base nos sintomas informados (`VERMELHO`, `AMARELO`, `VERDE`, `AZUL`).
* **Modelagem Tipada:** Entidades estruturadas com `struct Paciente`, `enum` para estados clínicos e `union DocumentoPaciente` (`CPF` ou `Cartão SUS`).
* **Estruturas de Dados Aplicadas (Fase 3):**
  * **Fila de Prioridade:** Controle da ordem de atendimento respeitando a gravidade e ordem de chegada (FIFO).
  * **Pilha (LIFO):** Histórico de operações recentes com suporte a *Desfazer (Undo)*.
  * **Lista Encadeada:** Gerenciamento dinâmico de pacientes em atendimento / leitos de observação.
  * **Árvore Binária de Busca (ABB):** Indexação rápida ($O(\log n)$) de prontuários finalizados.
* **Persistência em Disco:** Salvamento e recuperação automática de registros na pasta `data/`.

Para detalhes completos sobre a divisão de módulos, diagrama de dependências e fluxo de evolução, consulte [`docs/arquitetura.md`](docs/arquitetura.md).

## 🛠️ Pré-requisitos

Para compilar e executar localmente, você precisará de:

* Compilador **GCC** (suporte ao padrão C11)
* **Make** *(opcional, mas recomendado)*
* **Valgrind** *(opcional, para análise de vazamentos de memória)*
* **Docker** *(opcional, para execução em ambiente isolado)*

## 🚀 Como Compilar e Executar

### Opção 1: Usando Make (Linux / macOS / WSL)

```bash
# Compilar o projeto
make

# Compilar e executar o sistema
make run

# Executar verificação de memória com Valgrind
make memcheck

# Limpar arquivos compilados (build/ e bin/)
make clean

# Ver todos os comandos disponíveis (locais e Docker)
make help
```

### Opção 2: Usando Docker (Portabilidade entre Máquinas)

Com `make` instalado:

```bash
# Construir imagem e executar persistindo a pasta data/
make docker-run

# Compilar e rodar alterações locais sem precisar reconstruir a imagem
make docker-dev

# Executar auditoria de memória (Valgrind) via Docker
make docker-memcheck
```

Para comandos diretos sem `make` (Linux, macOS e Windows PowerShell), consulte o guia completo em [`docs/docker.md`](docs/docker.md).

### Opção 3: Compilação Manual via GCC (Windows / Linux)

Caso não tenha `make` nem `docker` instalados no sistema:

```bash
mkdir -p bin
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o bin/triagem
./bin/triagem
```

## 🤝 Fluxo de Contribuição da Equipe

1. Crie uma nova branch a partir da `main` atualizada:
   ```bash
   git checkout main && git pull origin main
   git checkout -b feature/nome-da-sua-tarefa
   ```
2. Implemente e teste suas alterações garantindo compilação sem warnings (`make clean && make`).
3. Envie sua branch e abra um **Pull Request** para revisão e validação no CI antes do merge na `main`.

## 👥 Equipe

* **Murilo** — Arquitetura, Núcleo de Dados, Árvore Binária de Busca e CI (`estruturas.c` / `paciente.c`)
* **Cauã Max** — Interface CLI, Triagem por Sintomas e Pilha de Histórico (`ui.c` / `main.c` / `estruturas.c`)
* **Guilherme** — Persistência em Disco, Fila de Prioridade e Listas Encadeadas (`arquivo.c` / `estruturas.c`)
* **Bento** — Validações de Domínio e Apoio à Persistência (`paciente.c` / `arquivo.c`)