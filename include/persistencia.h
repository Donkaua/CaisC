#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "projetos.h"
#define ARQUIVO_PROJETOS "data/projetos.txt"
// Gravacao e recuperacao de registros em TXT
int salvarArquivo(Projeto vetor[], int quantidade);
int carregarArquivo(Projeto vetor[]);
#endif
