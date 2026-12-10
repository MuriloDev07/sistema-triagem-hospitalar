# Compilador e flags de aviso/depuração
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude

# Diretórios e arquivos automáticos
SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))
TARGET = $(BIN_DIR)/triagem

# Configurações do Docker
IMAGE_NAME = sistema-triagem
DOCKER_VOL = -v "$(CURDIR)/data:/app/data"
DOCKER_DEV_VOL = -v "$(CURDIR):/app" -w /app

.PHONY: all clean run memcheck help docker-build docker-run docker-dev docker-memcheck docker-clean

all: $(TARGET)

# $@ = alvo (bin/triagem) | $^ = todas as dependências (.o)
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# $< = primeira dependência (o arquivo .c atual)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

memcheck: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# --- Automação Docker (Portabilidade entre máquinas) ---

docker-build:
	docker build -t $(IMAGE_NAME) .

docker-run: docker-build
	@mkdir -p data
	docker run -it --rm $(DOCKER_VOL) $(IMAGE_NAME)

# Compila e roda direto do diretório local sem precisar reconstruir a imagem
docker-dev:
	@mkdir -p data
	docker run -it --rm $(DOCKER_DEV_VOL) gcc:13-bookworm bash -c "make clean && make run"

# Roda o Valgrind dentro do container (útil no Windows ou PCs sem Valgrind)
docker-memcheck:
	docker run --rm $(DOCKER_DEV_VOL) gcc:13-bookworm bash -c "apt-get update -qq && apt-get install -y -qq valgrind >/dev/null && make clean && make memcheck"

docker-clean:
	-docker rmi $(IMAGE_NAME)

help:
	@echo "Comandos locais:"
	@echo "  make                 -> Compila o projeto"
	@echo "  make run             -> Compila e executa o sistema"
	@echo "  make memcheck        -> Roda com Valgrind (caça vazamentos de memória)"
	@echo "  make clean           -> Apaga arquivos compilados (build/ e bin/)"
	@echo ""
	@echo "Comandos Docker (outros computadores):"
	@echo "  make docker-build    -> Constrói a imagem Docker"
	@echo "  make docker-run      -> Constrói e roda o container persistindo data/"
	@echo "  make docker-dev      -> Compila e roda seu código atual sem rebuild"
	@echo "  make docker-memcheck -> Executa o Valgrind isolado via Docker"
	@echo "  make docker-clean    -> Remove a imagem local do Docker"