#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "persistencia.h"

/* Grava os registros na ordem original, um atributo por linha.
 * A ordem permite reconstruir a fila ao iniciar o programa. */
int salvarArquivo(Projeto vetor[], int quantidade) {
    FILE *arquivo = fopen(ARQUIVO_PROJETOS, "w");
    if (arquivo == NULL) {
        return 0;
    }
    fprintf(arquivo, "%d\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%d\n", vetor[i].idProjeto);
        fprintf(arquivo, "%d\n", vetor[i].idPesquisador);
        fprintf(arquivo, "%s\n", vetor[i].titulo);
        fprintf(arquivo, "%s\n", vetor[i].areaConhecimento);
        fprintf(arquivo, "%s\n", vetor[i].resumoAcademico);
        fprintf(arquivo, "%s\n", vetor[i].statusPublicacao);
    }
    int erro = ferror(arquivo);
    if (fclose(arquivo) != 0) {
        return 0;
    }
    return erro == 0;
}

// Le uma linha do arquivo, rejeitando textos vazios ou longos
static int lerLinhaArquivo(FILE *arquivo, char *texto, int tamanho) {
    if (fgets(texto, tamanho, arquivo) == NULL) {
        return 0;
    }
    int posicao = strcspn(texto, "\n");
    if (texto[posicao] != '\n') {
        int caractere = fgetc(arquivo);
        if (caractere != '\n' && caractere != EOF) {
            return 0;
        }
        if (ferror(arquivo)) {
            return 0;
        }
    }
    texto[posicao] = '\0';
    return strlen(texto) > 0;
}

// Le um inteiro nao negativo, verificando o limite do tipo int
static int lerInteiroArquivo(FILE *arquivo, int *numero) {
    char linha[20];
    if (!lerLinhaArquivo(arquivo, linha, sizeof(linha))) {
        return 0;
    }
    int valor = 0;
    for (int i = 0; linha[i] != '\0'; i++) {
        if (linha[i] < '0' || linha[i] > '9') {
            return 0;
        }
        int digito = linha[i] - '0';
        if (valor > (INT_MAX - digito) / 10) {
            return 0;
        }
        valor = valor * 10 + digito;
    }
    *numero = valor;
    return 1;
}

/* Recupera os dados e valida quantidade, atributos, IDs e status.
 * Retorna quantidade carregada, 0 se vazio/inexistente ou -1 em erro. */
int carregarArquivo(Projeto vetor[]) {
    FILE *arquivo = fopen(ARQUIVO_PROJETOS, "r");
    if (arquivo == NULL) {
        return errno == ENOENT ? 0 : -1;
    }
    // Um TXT inicialmente vazio representa zero projetos.
    int primeiro = fgetc(arquivo);
    if (primeiro == EOF) {
        int erro = ferror(arquivo);
        if (fclose(arquivo) != 0 || erro) {
            return -1;
        }
        return 0;
    }
    // Devolve o primeiro caractere para a leitura da quantidade.
    if (ungetc(primeiro, arquivo) == EOF) {
        fclose(arquivo);
        return -1;
    }
    int quantidade = 0;
    if (!lerInteiroArquivo(arquivo, &quantidade) || quantidade > MAX_PROJETOS) {
        fclose(arquivo);
        return -1;
    }
    for (int i = 0; i < quantidade; i++) {
        Projeto projeto = {0};
        // Le na mesma ordem usada na gravacao
        if (!lerInteiroArquivo(arquivo, &projeto.idProjeto) ||
            !lerInteiroArquivo(arquivo, &projeto.idPesquisador) ||
            !lerLinhaArquivo(arquivo, projeto.titulo, sizeof(projeto.titulo)) ||
            !lerLinhaArquivo(arquivo, projeto.areaConhecimento, sizeof(projeto.areaConhecimento)) ||
            !lerLinhaArquivo(arquivo, projeto.resumoAcademico, sizeof(projeto.resumoAcademico)) ||
            !lerLinhaArquivo(arquivo, projeto.statusPublicacao, sizeof(projeto.statusPublicacao))) {
            fclose(arquivo);
            return -1;
        }
        if (projeto.idProjeto <= 0 || projeto.idPesquisador <= 0) {
            fclose(arquivo);
            return -1;
        }
        if (strcmp(projeto.statusPublicacao, "Rascunho") != 0 &&
            strcmp(projeto.statusPublicacao, "Publicado") != 0) {
            fclose(arquivo);
            return -1;
        }
        // Impede IDs duplicados no arquivo
        for (int j = 0; j < i; j++) {
            if (vetor[j].idProjeto == projeto.idProjeto) {
                fclose(arquivo);
                return -1;
            }
        }
        vetor[i] = projeto;
    }
    if (fgetc(arquivo) != EOF || ferror(arquivo)) {
        fclose(arquivo);
        return -1;
    }
    if (fclose(arquivo) != 0) {
        return -1;
    }
    return quantidade;
}
