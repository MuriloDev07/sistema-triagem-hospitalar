# Guia de Compilação e Execução via Docker

Este guia reúne os comandos essenciais para compilar, executar e testar o **Sistema de Triagem Hospitalar** usando **Docker** em qualquer computador (inclusive nos laboratórios Windows da faculdade, sem precisar instalar `gcc` ou `make`).

> **Nota sobre caminhos:** Nos comandos abaixo, `$(pwd)` (no **Git Bash / Linux**) e `${PWD}` (no **PowerShell** do Windows) são variáveis automáticas do terminal que pegam o caminho da pasta atual do projeto.

---

## 1. Usando o `Makefile` (Quando `make` estiver instalado)

| Comando | O que faz |
| :--- | :--- |
| `make docker-run` | Constrói a imagem e roda o sistema persistindo os dados em `data/`. |
| `make docker-dev` | Compila e roda o código local na hora **sem precisar reconstruir a imagem**. |
| `make docker-memcheck` | Roda o **Valgrind** dentro do Docker para verificar vazamentos de memória. |
| `make docker-clean` | Remove a imagem local `sistema-triagem`. |

---

## 2. Comandos Diretos no Windows (Sem `make`)

Abra o terminal na **pasta raiz do projeto** e utilize a opção correspondente ao terminal aberto:

### A. Rodar o Projeto Completo (Build + Execução)

* **No Git Bash (Windows) / Linux / macOS:**
```bash
docker build -t sistema-triagem .
docker run -it --rm -v "$(pwd)/data:/app/data" sistema-triagem
```

* **No PowerShell (Windows):**
```powershell
docker build -t sistema-triagem .
docker run -it --rm -v "${PWD}/data:/app/data" sistema-triagem
```

### B. Modo Desenvolvimento Rápido (Testar edições sem `docker build`)

* **No Git Bash (Windows) / Linux / macOS:**
```bash
docker run -it --rm -v "$(pwd):/app" -w /app gcc:13-bookworm bash -c "make clean && make run"
```

* **No PowerShell (Windows):**
```powershell
docker run -it --rm -v "${PWD}:/app" -w /app gcc:13-bookworm bash -c "make clean && make run"
```

### C. Verificar Memória com Valgrind (PowerShell / Git Bash)

* **No Git Bash (Windows) / Linux / macOS:**
```bash
docker run --rm -v "$(pwd):/app" -w /app gcc:13-bookworm bash -c "apt-get update -qq && apt-get install -y -qq valgrind >/dev/null && make clean && make memcheck"
```

* **No PowerShell (Windows):**
```powershell
docker run --rm -v "${PWD}:/app" -w /app gcc:13-bookworm bash -c "apt-get update -qq && apt-get install -y -qq valgrind >/dev/null && make clean && make memcheck"
```

---

## 3. Limpeza Rápida

```bash
docker rmi sistema-triagem
```

> **Dica:** O próprio Docker cria a pasta `data/` automaticamente se ela ainda não existir. Caso troque entre compilar no Windows nativo e dentro do container Linux, rode `make clean` (ou apague `build/` e `bin/`) para evitar conflito de binários.