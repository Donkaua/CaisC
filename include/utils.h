#ifndef UTILS_H
#define UTILS_H
// Funcoes auxiliares de validacao e entrada
int validarId(int id);
void limparEntrada(void);
int lerTexto(char *texto, int tamanho);
int lerInteiro(int *numero);

// Controle da navegacao no terminal
void limparTela(void);
void pausarTela(void);
#endif
