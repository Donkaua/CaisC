
#include <stdio.h>
#include <string.h>

// Estrutura do projeto

typedef struct {

    int idProjeto;
    int idPesquisador;

    char titulo[100];
    char areaConhecimento[100];

} Projeto;

// Armazenamento

#define MAX_PROJETOS 100

Projeto projetos[MAX_PROJETOS];

int quantidadeProjetos = 0;

// Prototipos

void exibirMenu(void);
void cadastrarProjeto(void);
void listarProjetos(void);
void limparEntrada(void);
int existeProjeto(int id);
int validarId(int id);
void exibirProjeto(Projeto *projeto);

// Funcao principal

int main(void) {

    int opcao = -1;

    printf("Bem-vindo ao CAIS!\n");

    do {

        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            printf("Erro: digite um numero inteiro!\n");
            return 1;
        }

        limparEntrada();

        switch (opcao) {

            case 1:
                cadastrarProjeto();
                break;

            case 2:
                listarProjetos();
                break;

            case 0:
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

// Menu

void exibirMenu(void) {

    printf("\n=== MENU CAIS ===\n");
    printf("1 - Cadastrar projeto\n");
    printf("2 - Listar projetos\n");
    printf("0 - Sair\n");

    printf("Escolha uma opcao: ");
}

// Validacao

int validarId(int id) {

    if (id > 0) {
        return 1;
    } else {
        return 0;
    }
}

// Cadastro

void cadastrarProjeto(void) {

    if (quantidadeProjetos >= MAX_PROJETOS) {
        printf("Limite de projetos atingido!\n");
        return;
    }

    Projeto novoProjeto = {0};

    printf("Digite o ID do projeto: ");

    if (scanf("%d", &novoProjeto.idProjeto) != 1) {
        limparEntrada();
        printf("Erro: digite um numero inteiro!\n");
        return;
    }

    limparEntrada();

    printf("Digite o ID do pesquisador: ");

    if (scanf("%d", &novoProjeto.idPesquisador) != 1) {
        limparEntrada();
        printf("Erro: digite um numero inteiro!\n");
        return;
    }

    limparEntrada();

    if (validarId(novoProjeto.idProjeto) == 0 ||
        validarId(novoProjeto.idPesquisador) == 0) {

        printf("Erro: identificadores invalidos!\n");
        return;
    }

    printf("Digite o titulo do projeto: ");

    if (fgets(novoProjeto.titulo,
              sizeof(novoProjeto.titulo), stdin) == NULL) {

        printf("Erro ao ler o titulo!\n");
        return;
    }

    novoProjeto.titulo[
        strcspn(novoProjeto.titulo, "\n")
    ] = '\0';

    printf("Digite a area de conhecimento: ");

    if (fgets(novoProjeto.areaConhecimento,
              sizeof(novoProjeto.areaConhecimento),
              stdin) == NULL) {

        printf("Erro ao ler a area!\n");
        return;
    }

    novoProjeto.areaConhecimento[
        strcspn(novoProjeto.areaConhecimento, "\n")
    ] = '\0';

    if (strlen(novoProjeto.titulo) == 0 ||
        strlen(novoProjeto.areaConhecimento) == 0) {

        printf("Erro: campos obrigatorios vazios!\n");
        return;
    }

    projetos[quantidadeProjetos] = novoProjeto;

    quantidadeProjetos++;

    printf("Cadastro realizado com sucesso!\n");

    if (existeProjeto(novoProjeto.idProjeto) == 1) {

    printf("Erro: ID do projeto ja cadastrado!\n");
    return;
}

}


// Listagem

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

// Limpeza da entrada

void limparEntrada(void) {

    int caractere;

    while ((caractere = getchar()) != '\n' &&
           caractere != EOF) {
    }
}

int existeProjeto(int id) {

    for (int i = 0; i < quantidadeProjetos; i++) {

        if (projetos[i].idProjeto == id) {
            return 1;
        }
    }

    return 0;
}

void exibirProjeto(Projeto *projeto) {

    if (projeto == NULL) {
        return;
    }

    printf("ID: %d\n", projeto->idProjeto);

    printf("Pesquisador: %d\n",
           projeto->idPesquisador);

    printf("Titulo: %s\n", projeto->titulo);

    printf("Area: %s\n",
           projeto->areaConhecimento);
}
