#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include "utils.h"

// Verifica se o ID e positivo
int validarId(int id) {
    return id > 0;
}

// Descarta caracteres restantes na linha
void limparEntrada(void) {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }
}

/* Le uma linha dentro da capacidade do vetor.
 * Rejeita textos vazios, longos ou compostos apenas por espacos. */
int lerTexto(char *texto, int tamanho) {
    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }
    int posicao = strcspn(texto, "\n");
    if (texto[posicao] != '\n') {
        int caractere = getchar();
        if (caractere != '\n' && caractere != EOF) {
            limparEntrada();
            return 0;
        }
        if (ferror(stdin)) {
            return 0;
        }
    }
    texto[posicao] = '\0';
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!isspace((unsigned char) texto[i])) {
            return 1;
        }
    }
    return 0;
}

/* Converte a linha inteira usando strtol, verificando limites.
 * Retorna 1 (sucesso), 0 (invalido) ou -1 (fim/erro de entrada). */
int lerInteiro(int *numero) {
    char texto[50];
    if (!lerTexto(texto, sizeof(texto))) {
        if (feof(stdin) || ferror(stdin)) {
            return -1;
        }
        return 0;
    }
    char *fim;
    errno = 0;
    long valor = strtol(texto, &fim, 10);
    if (fim == texto) {
        return 0;
    }
    while (isspace((unsigned char) *fim)) {
        fim++;
    }
    if (*fim != '\0' || errno == ERANGE || valor > INT_MAX || valor < INT_MIN) {
        return 0;
    }
    *numero = (int) valor;
    return 1;
}

// ================= Controle do terminal ================= //
// Limpa a tela conforme o sistema operacional.
void limparTela(void) {
    fflush(stdout);
#ifdef _WIN32
    system("cls");
#else
    const char *terminal = getenv("TERM");
    if (terminal != NULL && strcmp(terminal, "dumb") != 0) {
        system("clear");
    }
#endif
}

// Aguarda ENTER antes de voltar ao menu.
void pausarTela(void) {
    if (feof(stdin) || ferror(stdin)) {
        return;
    }
    printf("\nPressione ENTER para voltar ao menu...");
    fflush(stdout);
    limparEntrada();
}
