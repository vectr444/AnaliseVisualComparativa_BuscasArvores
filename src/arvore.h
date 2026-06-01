#ifndef ARVORE_H
#define ARVORE_H

/* ======================================================================
 * Arvore Binaria de Busca (BST) - Interface
 *
 * Todas as funcoes sao ITERATIVAS para evitar stack overflow
 * em arvores degeneradas com milhoes de nos.
 * ====================================================================== */

/* No da arvore binaria de busca */
typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

/* Cria um novo no com o valor informado */
No* criarNo(int valor);

/* Insere um valor na arvore de forma ITERATIVA.
 * Retorna a raiz da arvore (pode mudar se a arvore estava vazia). */
No* inserirIterativo(No *raiz, int valor);

/* Busca um valor na arvore de forma ITERATIVA.
 * Retorna 1 se encontrou, 0 caso contrario.
 * Armazena o numero de comparacoes realizadas em *comparacoes. */
int buscarNaArvore(No *raiz, int valor, long long *comparacoes);

/* Calcula a altura da arvore de forma ITERATIVA (DFS com pilha explicita).
 * Retorna 0 se a arvore estiver vazia. */
long long calcularAltura(No *raiz);

/* Libera toda a memoria da arvore de forma ITERATIVA.
 * Usa pilha explicita no heap para evitar stack overflow. */
void liberarArvore(No *raiz);

/* Exporta a arvore no formato DOT (Graphviz).
 * Gera um arquivo .dot que pode ser visualizado com Graphviz. */
void exportarDOT(No *raiz, const char *nomeArquivo);

#endif /* ARVORE_H */
