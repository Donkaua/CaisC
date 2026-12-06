# Configuracao do compilador
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -Iinclude
TARGET = cais.exe
SRC = src/main.c src/projetos.c src/fila.c src/utils.c \
      src/ordenacao.c src/busca.c src/persistencia.c
HEADERS = $(wildcard include/*.h)

.PHONY: all run clean
all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
