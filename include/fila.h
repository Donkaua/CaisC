#ifndef FILA_H
#define FILA_H
#define MAX_FILA 100

// Fila circular de identificadores de projetos
typedef struct {
    int ids[MAX_FILA];
    int inicio;     // Primeiro elemento
    int fim;        // Proxima posicao de insercao
    int quantidade;
} Fila;

void inicializarFila(Fila *fila);
int filaVazia(Fila *fila);
int filaCheia(Fila *fila);
int enfileirar(Fila *fila, int id);
int desenfileirar(Fila *fila);
int consultarInicio(Fila *fila);
void exibirFila(Fila *fila);
int removerDaFila(Fila *fila, int id);
#endif
