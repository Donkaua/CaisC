#include <string.h>
#include "ordenacao.h"

// Troca structs completas, preservando todos os atributos
static void trocarProjetos(Projeto *a, Projeto *b) {
    Projeto temporario = *a;
    *a = *b;
    *b = temporario;
}

/* Bubble Sort: compara vizinhos e leva o maior elemento
 * restante a sua posicao definitiva a cada passagem. O(n^2). */
void ordenarPorId(Projeto vetor[], int quantidade) {
    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = 0; j < quantidade - 1 - i; j++) {
            if (vetor[j].idProjeto > vetor[j + 1].idProjeto) {
                trocarProjetos(&vetor[j], &vetor[j + 1]);
            }
        }
    }
}

// Bubble Sort por titulo, com comparacao lexicografica (strcmp)
void ordenarPorTitulo(Projeto vetor[], int quantidade) {
    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = 0; j < quantidade - 1 - i; j++) {
            if (strcmp(vetor[j].titulo, vetor[j + 1].titulo) > 0) {
                trocarProjetos(&vetor[j], &vetor[j + 1]);
            }
        }
    }
}
