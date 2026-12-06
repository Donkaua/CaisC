#include "busca.h"

/* Busca binaria em vetor ordenado por ID crescente.
 * Descarta aproximadamente metade da regiao a cada iteracao.
 * Retorna o indice encontrado ou -1. O(log n). */
int buscaBinariaPorId(Projeto vetor[], int quantidade, int id) {
    int inicio = 0;
    int fim = quantidade - 1;
    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;
        if (vetor[meio].idProjeto == id) {
            return meio;
        }
        if (vetor[meio].idProjeto < id) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}
