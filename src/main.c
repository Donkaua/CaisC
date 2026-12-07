#include <stdio.h>
#include "projetos.h"
#include "utils.h"

void exibirMenu(void);

// Controla a inicializacao, o menu e o encerramento do sistema
int main(void) {
    int opcao = -1;
    limparTela();
    if (!inicializarProjetos()) {
        return 1;
    }
    printf("Bem-vindo ao CAIS!\n");
    do {
        exibirMenu();
        int leitura = lerInteiro(&opcao);
        // Trata o fim da entrada
        if (leitura == -1) {
            if (!salvarProjetos()) {
                printf("Erro ao salvar os projetos!\n");
                return 1;
            }
            return 0;
        }
        if (leitura != 1) {
            printf("Erro: digite um numero inteiro!\n");
            opcao = -1;
            pausarTela();
            limparTela();
            continue;
        }
        // Remove o menu antes de executar a opcao.
        limparTela();
        switch (opcao) {
            case 1: cadastrarProjeto(); break;
            case 2: listarProjetos(); break;
            case 3: listarFilaAprovacao(); break;
            case 4: consultarProjeto(); break;
            case 5: atualizarProjeto(); break;
            case 6: excluirProjeto(); break;
            case 7: processarProximoProjeto(); break;
            case 8: listarOrdenadosPorId(); break;
            case 9: listarOrdenadosPorTitulo(); break;
            case 10: consultarProjetoBinario(); break;
            case 0:
                // Mantem o sistema aberto caso a gravacao falhe
                if (!salvarProjetos()) {
                    printf("Erro ao salvar os projetos!\n");
                    opcao = -1;
                    break;
                }
                printf("Projetos salvos com sucesso!\n");
                printf("Encerrando sistema...\n");
                break;
            default: printf("Opcao invalida!\n");
        }
        // Mantem o resultado visivel ate o usuario pressionar ENTER.
        if (opcao != 0) {
            pausarTela();
            limparTela();
        }
    } while (opcao != 0);
    return 0;
}

// Apresenta as opcoes disponiveis
void exibirMenu(void) {
    printf("\n=== MENU CAIS ===\n");
    printf("1 - Cadastrar projeto\n");
    printf("2 - Listar projetos\n");
    printf("3 - Visualizar fila de aprovacao\n");
    printf("4 - Consultar projeto por ID\n");
    printf("5 - Atualizar projeto\n");
    printf("6 - Excluir projeto\n");
    printf("7 - Processar proximo projeto\n");
    printf("8 - Ordenar projetos por ID\n");
    printf("9 - Ordenar projetos por titulo\n");
    printf("10 - Buscar projeto (busca binaria)\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}
