# CAIS — Estrutura de Dados

Projeto acadêmico da disciplina de Estrutura de Dados do curso de Análise e Desenvolvimento de Sistemas da FICR. Implementa uma versão simplificada do gerenciamento de projetos acadêmicos do CAIS em C99, independente do backend Java.

## Funcionalidades

- CRUD de projetos acadêmicos, com validação de entradas e IDs duplicados.
- Fila circular de aprovação FIFO: cadastro em Rascunho, processamento em Publicado.
- Listagem por ID ou título com Bubble Sort sobre uma cópia dos registros.
- Consulta por busca linear e busca binária.
- Persistência em TXT e reconstrução da fila ao iniciar.

## Organização

- `src/main.c`: menu e fluxo principal.
- `src/projetos.c`: CRUD e integração dos módulos.
- `src/fila.c`: fila circular FIFO.
- `src/ordenacao.c`: Bubble Sort.
- `src/busca.c`: busca binária.
- `src/utils.c`: validação e leitura de entradas.
- `src/persistencia.c`: leitura e gravação de TXT.
- `include/`: cabeçalhos dos módulos.
- `data/`: armazenamento local, gerado durante a execução.

## Compilação e execução

Execute na raiz do projeto com GCC instalado:

```powershell
gcc -std=c99 -Wall -Wextra -pedantic -Iinclude src/main.c src/projetos.c src/fila.c src/utils.c src/ordenacao.c src/busca.c src/persistencia.c -o cais.exe
.\cais.exe
```

Alternativamente, em um terminal compatível com GNU Make (ex.: MSYS2):

```bash
make
make run
make clean
```

## Estruturas de dados e complexidade

| Operação | Complexidade no pior caso |
|---|---|
| Enfileirar/desenfileirar | O(1) |
| Remover ID específico da fila | O(n) |
| Busca linear | O(n) |
| Busca binária isolada | O(log n) |
| Bubble Sort | O(n²) |

A consulta binária completa inclui ordenação prévia e, portanto, custa O(n²). A ordenação não altera a ordem da fila nem a dos registros originais.

## Persistência e limitações

Os dados são gravados em `data/projetos.txt` ao encerrar normalmente. Ao reiniciar, os rascunhos voltam à fila na ordem original. A pasta `data` deve existir e o programa deve ser executado a partir da raiz.

O sistema suporta até 100 projetos, IDs manuais e um pesquisador por projeto (simplificação didática). A comparação de títulos distingue maiúsculas de minúsculas. Não há integração com SQL Server. Fechamento forçado pode perder alterações ainda não salvas; falha de gravação pode comprometer o TXT anterior.
