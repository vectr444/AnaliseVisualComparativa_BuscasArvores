# ======================================================================
# Makefile - SA2 Analise Visual e Comparativa de Buscas e Arvores
# Compilador: gcc (MinGW no Windows)
# ======================================================================

CC = gcc
CFLAGS = -Wall -Wextra -O2
SRCS = src/main.c src/arvore.c src/buscas.c
TARGET = experimento.exe

# Compila o programa
all: $(TARGET)

$(TARGET): $(SRCS) src/arvore.h src/buscas.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# Compila e executa
run: $(TARGET)
	./$(TARGET)

# Remove executavel e arquivos gerados
clean:
	-del /f $(TARGET) 2>nul

.PHONY: all run clean
