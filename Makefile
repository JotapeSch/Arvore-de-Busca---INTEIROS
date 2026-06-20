# Diretórios
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Compilador e Flags
# O -I$(INC_DIR) diz para o GCC procurar os arquivos .h dentro da pasta include
CC = gcc
CFLAGS = -Wall -Wextra -g -I$(INC_DIR)
LDFLAGS = -lncurses

# Arquivos
# Pega todos os .c de src/ e mapeia para .o em obj/
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
EXEC = $(BIN_DIR)/arvore_binaria

# Regra principal
all: dirs $(EXEC)

# Cria os diretórios obj/ e bin/ caso eles não existam
dirs:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Linkagem final do executável
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compilação de cada arquivo objeto (.c para .o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpa os executáveis e objetos (basta deletar as pastas e recriar)
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Evita conflitos caso existam arquivos com nomes como "all" ou "clean"
.PHONY: all dirs clean