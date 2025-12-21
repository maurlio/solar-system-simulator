# Variáveis do Compilador
CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lglfw -lGL -lGLEW -lGLU -lm

# Caminhos
SRC_DIR = src
BUILD_DIR = build
TARGET = $(BUILD_DIR)/solar_system_simulator

# Arquivos fonte
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Regra padrão
all: $(TARGET)

# Linkagem
$(TARGET): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilação dos objetos
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean