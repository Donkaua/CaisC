#include <stdio.h>
#include "fila.h"

// Prepara uma fila vazia
void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

// Verifica se a fila esta vazia ou cheia
int filaVazia(Fila *fila) {
    return fila->quantidade == 0;
}
int filaCheia(Fila *fila) {
    return fila->quantidade == MAX_FILA;
}

/* Insere no final logico. O operador % reutiliza as posicoes
 * do vetor circular. Retorna 1 em caso de sucesso. O(1). */
int enfileirar(Fila *fila, int id) {
    if (filaCheia(fila)) {
        return 0;
    }
    fila->ids[fila->fim] = id;
    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->quantidade++;
    return 1;
}

/* Remove o primeiro elemento, respeitando FIFO. O(1).
 * Retorna o ID removido ou -1 se a fila estiver vazia. */
int desenfileirar(Fila *fila) {
    if (filaVazia(fila)) {
        return -1;
    }
    int id = fila->ids[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->quantidade--;
    return id;
}

// Consulta o primeiro ID sem remover
int consultarInicio(Fila *fila) {
    if (filaVazia(fila)) {
        return -1;
    }
    return fila->ids[fila->inicio];
}

// Percorre a fila na ordem logica de chegada
void exibirFila(Fila *fila) {
    if (filaVazia(fila)) {
        printf("Fila de aprovacao vazia!\n");
        return;
    }
    printf("\n=== FILA DE APROVACAO ===\n");
    for (int i = 0; i < fila->quantidade; i++) {
        int indice = (fila->inicio + i) % MAX_FILA;
        printf("%d - Projeto ID: %d\n", i + 1, fila->ids[indice]);
    }
}

/* Remove o ID de um cadastro excluido. Percorre exatamente a
 * quantidade original e reinsere os demais na ordem FIFO. O(n). */
int removerDaFila(Fila *fila, int id) {
    int quantidadeOriginal = fila->quantidade;
    int removido = 0;
    for (int i = 0; i < quantidadeOriginal; i++) {
        int atual = desenfileirar(fila);
        if (atual == id) {
            removido = 1;
        } else {
            enfileirar(fila, atual);
        }
    }
    return removido;
}
