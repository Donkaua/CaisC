#include <stdio.h>
#include <string.h>
#include "projetos.h"
#include "utils.h"
#include "fila.h"
#include "ordenacao.h"
#include "busca.h"
#include "persistencia.h"

// ================= Armazenamento ================= //
static Projeto projetos[MAX_PROJETOS];
static int quantidadeProjetos = 0;
static Fila filaAprovacao;

// Salva as alteracoes no TXT sem depender do encerramento.
static void salvarAutomaticamente(void) {
    if (salvarProjetos()) {
        printf("Dados salvos no arquivo TXT!\n");
    } else {
        printf("Erro ao salvar! Alteracoes mantidas na memoria.\n");
    }
}

// ================= Inicializacao ================= //
/* Recupera registros do TXT e reconstroi a fila com os rascunhos,
 * preservando a ordem original de cadastro. */
int inicializarProjetos(void) {
    inicializarFila(&filaAprovacao);
    int total = carregarArquivo(projetos);
    if (total == -1) {
        printf("Erro ao carregar os projetos!\n");
        return 0;
    }
    quantidadeProjetos = total;
    for (int i = 0; i < quantidadeProjetos; i++) {
        if (strcmp(projetos[i].statusPublicacao, "Rascunho") == 0) {
            if (!enfileirar(&filaAprovacao, projetos[i].idProjeto)) {
                printf("Erro ao reconstruir a fila!\n");
                return 0;
            }
        }
    }
    printf("%d projeto(s) recuperado(s).\n", quantidadeProjetos);
    return 1;
}

// ================= Cadastro ================= //
/* Valida os dados, impede IDs duplicados, define o status inicial
 * como Rascunho e inclui o ID na fila antes de armazenar o projeto. */
void cadastrarProjeto(void) {
    if (quantidadeProjetos >= MAX_PROJETOS) {
        printf("Limite de projetos atingido!\n");
        return;
    }
    Projeto novoProjeto = {0};
    printf("Digite o ID do projeto: ");
    if (lerInteiro(&novoProjeto.idProjeto) != 1) {
        printf("Erro: ID invalido!\n");
        return;
    }
    printf("Digite o ID do pesquisador: ");
    if (lerInteiro(&novoProjeto.idPesquisador) != 1) {
        printf("Erro: ID invalido!\n");
        return;
    }
    if (!validarId(novoProjeto.idProjeto) || !validarId(novoProjeto.idPesquisador)) {
        printf("Erro: identificadores invalidos!\n");
        return;
    }
    if (existeProjeto(novoProjeto.idProjeto)) {
        printf("Erro: ID do projeto ja cadastrado!\n");
        return;
    }
    printf("Digite o titulo do projeto: ");
    if (!lerTexto(novoProjeto.titulo, sizeof(novoProjeto.titulo))) {
        printf("Erro: titulo invalido!\n");
        return;
    }
    printf("Digite a area de conhecimento: ");
    if (!lerTexto(novoProjeto.areaConhecimento, sizeof(novoProjeto.areaConhecimento))) {
        printf("Erro: area invalida!\n");
        return;
    }
    printf("Digite o resumo academico: ");
    if (!lerTexto(novoProjeto.resumoAcademico, sizeof(novoProjeto.resumoAcademico))) {
        printf("Erro: resumo invalido!\n");
        return;
    }
    strcpy(novoProjeto.statusPublicacao, "Rascunho");
    if (!enfileirar(&filaAprovacao, novoProjeto.idProjeto)) {
        printf("Erro: fila de aprovacao cheia!\n");
        return;
    }
    projetos[quantidadeProjetos] = novoProjeto;
    quantidadeProjetos++;
    printf("Cadastro realizado com sucesso!\n");
    printf("Projeto inserido na fila de aprovacao!\n");
    salvarAutomaticamente();
}

// ================= Listagem ================= //
// Exibe os registros na ordem original
void listarProjetos(void) {
    if (quantidadeProjetos == 0) {
        printf("Nenhum projeto cadastrado!\n");
        return;
    }
    for (int i = 0; i < quantidadeProjetos; i++) {
        printf("\n=== PROJETO %d ===\n", i + 1);
        exibirProjeto(&projetos[i]);
    }
}

// Apresenta os atributos de um projeto recebido por ponteiro
void exibirProjeto(Projeto *projeto) {
    if (projeto == NULL) {
        return;
    }
    printf("ID: %d\n", projeto->idProjeto);
    printf("Pesquisador: %d\n", projeto->idPesquisador);
    printf("Titulo: %s\n", projeto->titulo);
    printf("Area: %s\n", projeto->areaConhecimento);
    printf("Resumo academico: %s\n", projeto->resumoAcademico);
    printf("Status: %s\n", projeto->statusPublicacao);
}

// ================= Busca linear ================= //
// Retorna o indice encontrado ou -1. Nao exige ordenacao. O(n).
int buscarIndiceProjeto(int id) {
    for (int i = 0; i < quantidadeProjetos; i++) {
        if (projetos[i].idProjeto == id) {
            return i;
        }
    }
    return -1;
}

// Verifica se o ID ja existe
int existeProjeto(int id) {
    return buscarIndiceProjeto(id) != -1;
}

// Consulta individual por busca linear
void consultarProjeto(void) {
    int id = 0;
    printf("Digite o ID do projeto: ");
    if (lerInteiro(&id) != 1) {
        printf("Erro: ID invalido!\n");
        return;
    }
    int indice = buscarIndiceProjeto(id);
    if (indice == -1) {
        printf("Projeto nao encontrado!\n");
        return;
    }
    printf("\n=== PROJETO ENCONTRADO ===\n");
    exibirProjeto(&projetos[indice]);
}

// ================= Atualizacao ================= //
/* Edita uma copia temporaria para evitar alteracoes parciais.
 * Preserva os identificadores e o status de publicacao. */
void atualizarProjeto(void) {
    int id = 0;
    printf("Digite o ID do projeto: ");
    if (lerInteiro(&id) != 1) {
        printf("Erro: ID invalido!\n");
        return;
    }
    int indice = buscarIndiceProjeto(id);
    if (indice == -1) {
        printf("Projeto nao encontrado!\n");
        return;
    }
    printf("\n=== DADOS ATUAIS ===\n");
    exibirProjeto(&projetos[indice]);
    Projeto atualizado = projetos[indice];
    printf("\nDigite o novo titulo: ");
    if (!lerTexto(atualizado.titulo, sizeof(atualizado.titulo))) {
        printf("Erro: titulo invalido!\n");
        return;
    }
    printf("Digite a nova area de conhecimento: ");
    if (!lerTexto(atualizado.areaConhecimento, sizeof(atualizado.areaConhecimento))) {
        printf("Erro: area invalida!\n");
        return;
    }
    printf("Digite o novo resumo academico: ");
    if (!lerTexto(atualizado.resumoAcademico, sizeof(atualizado.resumoAcademico))) {
        printf("Erro: resumo invalido!\n");
        return;
    }
    projetos[indice] = atualizado;
    printf("Projeto atualizado com sucesso!\n");
    salvarAutomaticamente();
}

// ================= Exclusao ================= //
/* Solicita confirmacao, remove o ID da fila se pendente e desloca
 * os elementos posteriores do vetor, preservando sua ordem. */
void excluirProjeto(void) {
    int id = 0;
    char confirmacao[10];
    printf("Digite o ID do projeto: ");
    if (lerInteiro(&id) != 1) {
        printf("Erro: ID invalido!\n");
        return;
    }
    int indice = buscarIndiceProjeto(id);
    if (indice == -1) {
        printf("Projeto nao encontrado!\n");
        return;
    }
    exibirProjeto(&projetos[indice]);
    printf("\nConfirma a exclusao? (S/N): ");
    if (!lerTexto(confirmacao, sizeof(confirmacao))) {
        printf("Exclusao cancelada!\n");
        return;
    }
    if (strcmp(confirmacao, "S") != 0 && strcmp(confirmacao, "s") != 0) {
        printf("Exclusao cancelada!\n");
        return;
    }
    removerDaFila(&filaAprovacao, id);
    for (int i = indice; i < quantidadeProjetos - 1; i++) {
        projetos[i] = projetos[i + 1];
    }
    quantidadeProjetos--;
    printf("Projeto excluido com sucesso!\n");
    salvarAutomaticamente();
}

// ================= Fila de aprovacao ================= //
// Exibe os IDs pendentes em ordem FIFO
void listarFilaAprovacao(void) {
    exibirFila(&filaAprovacao);
}

/* Publica o primeiro projeto da fila. Remove apenas seu ID
 * da fila; o cadastro continua armazenado no vetor principal. */
void processarProximoProjeto(void) {
    if (filaVazia(&filaAprovacao)) {
        printf("Nenhum projeto aguardando aprovacao!\n");
        return;
    }
    int id = consultarInicio(&filaAprovacao);
    int indice = buscarIndiceProjeto(id);
    if (indice == -1) {
        printf("Erro: projeto nao encontrado!\n");
        return;
    }
    strcpy(projetos[indice].statusPublicacao, "Publicado");
    desenfileirar(&filaAprovacao);
    printf("Projeto publicado com sucesso!\n");
    printf("\n=== PROJETO PROCESSADO ===\n");
    exibirProjeto(&projetos[indice]);
    salvarAutomaticamente();
}

// ================= Listagens ordenadas ================= //
/* Ordena uma copia por ID sem modificar o vetor original ou a fila. */
void listarOrdenadosPorId(void) {
    if (quantidadeProjetos == 0) {
        printf("Nenhum projeto cadastrado!\n");
        return;
    }
    Projeto copia[MAX_PROJETOS];
    for (int i = 0; i < quantidadeProjetos; i++) {
        copia[i] = projetos[i];
    }
    ordenarPorId(copia, quantidadeProjetos);
    printf("\n=== PROJETOS ORDENADOS POR ID ===\n");
    for (int i = 0; i < quantidadeProjetos; i++) {
        printf("\n=== PROJETO %d ===\n", i + 1);
        exibirProjeto(&copia[i]);
    }
}

// Ordena uma copia por titulo, preservando a ordem de cadastro
void listarOrdenadosPorTitulo(void) {
    if (quantidadeProjetos == 0) {
        printf("Nenhum projeto cadastrado!\n");
        return;
    }
    Projeto copia[MAX_PROJETOS];
    for (int i = 0; i < quantidadeProjetos; i++) {
        copia[i] = projetos[i];
    }
    ordenarPorTitulo(copia, quantidadeProjetos);
    printf("\n=== PROJETOS ORDENADOS POR TITULO ===\n");
    for (int i = 0; i < quantidadeProjetos; i++) {
        printf("\n=== PROJETO %d ===\n", i + 1);
        exibirProjeto(&copia[i]);
    }
}

// ================= Busca binaria ================= //
/* Ordena uma copia por ID antes de executar a busca binaria.
 * O indice retornado pertence a copia. Custo total O(n^2). */
void consultarProjetoBinario(void) {
    if (quantidadeProjetos == 0) {
        printf("Nenhum projeto cadastrado!\n");
        return;
    }
    int id = 0;
    printf("Digite o ID do projeto: ");
    if (lerInteiro(&id) != 1 || !validarId(id)) {
        printf("Erro: ID invalido!\n");
        return;
    }
    Projeto copia[MAX_PROJETOS];
    for (int i = 0; i < quantidadeProjetos; i++) {
        copia[i] = projetos[i];
    }
    ordenarPorId(copia, quantidadeProjetos);
    int indice = buscaBinariaPorId(copia, quantidadeProjetos, id);
    if (indice == -1) {
        printf("Projeto nao encontrado!\n");
        return;
    }
    printf("\n=== PROJETO ENCONTRADO ===\n");
    exibirProjeto(&copia[indice]);
}

// ================= Persistencia ================= //
// Encaminha os registros atuais ao modulo de persistencia
int salvarProjetos(void) {
    return salvarArquivo(projetos, quantidadeProjetos);
}
