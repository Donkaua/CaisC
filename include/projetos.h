#ifndef PROJETOS_H
#define PROJETOS_H

#define MAX_PROJETOS 100

// Estrutura simplificada de um projeto academico
typedef struct {
    int idProjeto;
    int idPesquisador;
    char titulo[100];
    char areaConhecimento[100];
    char resumoAcademico[500];
    char statusPublicacao[20];
} Projeto;

// Inicializacao e persistencia
int inicializarProjetos(void);
int salvarProjetos(void);
// Operacoes CRUD
void cadastrarProjeto(void);
void listarProjetos(void);
void consultarProjeto(void);
void atualizarProjeto(void);
void excluirProjeto(void);
void exibirProjeto(Projeto *projeto);
// Busca linear
int buscarIndiceProjeto(int id);
int existeProjeto(int id);
// Fila de aprovacao
void listarFilaAprovacao(void);
void processarProximoProjeto(void);
// Listagens ordenadas e busca binaria
void listarOrdenadosPorId(void);
void listarOrdenadosPorTitulo(void);
void consultarProjetoBinario(void);
#endif
