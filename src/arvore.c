/*
 * arvore.c - Implementacao da Arvore Binaria de Busca
 *
 * Todas as funcoes sao ITERATIVAS para evitar estouro de pilha
 * em arvores degeneradas (ex: insercao de dados ordenados).
 * Uma arvore com 1.000.000 de nos inseridos em ordem teria
 * altura 1.000.000, causando stack overflow se usasse recursao.
 */

#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

/* ====================================================================== */
/*                          CRIAR NO                                       */
/* ====================================================================== */

No* criarNo(int valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: falha ao alocar memoria para no.\n");
        return NULL;
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* ====================================================================== */
/*                     INSERCAO ITERATIVA                                  */
/* ====================================================================== */

No* inserirIterativo(No *raiz, int valor) {
    No *novo = criarNo(valor);
    if (novo == NULL) return raiz;

    /* Arvore vazia: o novo no eh a raiz */
    if (raiz == NULL) {
        return novo;
    }

    /* Percorre a arvore ate encontrar a posicao correta */
    No *atual = raiz;
    while (1) {
        if (valor < atual->valor) {
            if (atual->esq == NULL) {
                atual->esq = novo;
                break;
            }
            atual = atual->esq;
        } else if (valor > atual->valor) {
            if (atual->dir == NULL) {
                atual->dir = novo;
                break;
            }
            atual = atual->dir;
        } else {
            /* Valor duplicado: ignora */
            free(novo);
            break;
        }
    }

    return raiz;
}

/* ====================================================================== */
/*                      BUSCA ITERATIVA                                    */
/* ====================================================================== */

int buscarNaArvore(No *raiz, int valor, long long *comparacoes) {
    *comparacoes = 0;
    No *atual = raiz;

    while (atual != NULL) {
        (*comparacoes)++;
        if (valor == atual->valor) {
            return 1; /* Encontrado */
        } else if (valor < atual->valor) {
            atual = atual->esq;
        } else {
            atual = atual->dir;
        }
    }

    return 0; /* Nao encontrado */
}

/* ====================================================================== */
/*                   ALTURA ITERATIVA (DFS com pilha)                      */
/* ====================================================================== */

/* Estrutura para a pilha usada no calculo da altura */
typedef struct {
    No *no;
    long long profundidade;
} ItemPilha;

long long calcularAltura(No *raiz) {
    if (raiz == NULL) return 0;

    long long maxAltura = 0;

    /* Pilha dinamica no heap */
    long long capacidade = 1024;
    long long topo = 0;
    ItemPilha *pilha = (ItemPilha *)malloc(sizeof(ItemPilha) * (size_t)capacidade);
    if (pilha == NULL) {
        printf("Erro: sem memoria para calcular altura.\n");
        return -1;
    }

    /* Empilha a raiz com profundidade 1 */
    pilha[topo].no = raiz;
    pilha[topo].profundidade = 1;
    topo++;

    while (topo > 0) {
        /* Desempilha */
        topo--;
        No *atual = pilha[topo].no;
        long long profAtual = pilha[topo].profundidade;

        /* Atualiza altura maxima */
        if (profAtual > maxAltura) {
            maxAltura = profAtual;
        }

        /* Empilha filhos (se existirem) */
        if (atual->dir != NULL) {
            if (topo >= capacidade) {
                capacidade *= 2;
                pilha = (ItemPilha *)realloc(pilha, sizeof(ItemPilha) * (size_t)capacidade);
                if (pilha == NULL) {
                    printf("Erro: sem memoria ao expandir pilha.\n");
                    return maxAltura;
                }
            }
            pilha[topo].no = atual->dir;
            pilha[topo].profundidade = profAtual + 1;
            topo++;
        }

        if (atual->esq != NULL) {
            if (topo >= capacidade) {
                capacidade *= 2;
                pilha = (ItemPilha *)realloc(pilha, sizeof(ItemPilha) * (size_t)capacidade);
                if (pilha == NULL) {
                    printf("Erro: sem memoria ao expandir pilha.\n");
                    return maxAltura;
                }
            }
            pilha[topo].no = atual->esq;
            pilha[topo].profundidade = profAtual + 1;
            topo++;
        }
    }

    free(pilha);
    return maxAltura;
}

/* ====================================================================== */
/*                 LIBERACAO ITERATIVA (pilha explicita)                    */
/* ====================================================================== */

void liberarArvore(No *raiz) {
    if (raiz == NULL) return;

    /* Pilha para percorrer a arvore sem recursao */
    long long capacidade = 1024;
    long long topo = 0;
    No **pilha = (No **)malloc(sizeof(No *) * (size_t)capacidade);
    if (pilha == NULL) {
        printf("Erro: sem memoria para liberar arvore.\n");
        return;
    }

    pilha[topo++] = raiz;

    while (topo > 0) {
        No *atual = pilha[--topo];

        /* Empilha filhos antes de liberar o no */
        if (atual->dir != NULL) {
            if (topo >= capacidade) {
                capacidade *= 2;
                pilha = (No **)realloc(pilha, sizeof(No *) * (size_t)capacidade);
                if (pilha == NULL) {
                    printf("Erro: realloc falhou durante liberacao.\n");
                    return;
                }
            }
            pilha[topo++] = atual->dir;
        }

        if (atual->esq != NULL) {
            if (topo >= capacidade) {
                capacidade *= 2;
                pilha = (No **)realloc(pilha, sizeof(No *) * (size_t)capacidade);
                if (pilha == NULL) {
                    printf("Erro: realloc falhou durante liberacao.\n");
                    return;
                }
            }
            pilha[topo++] = atual->esq;
        }

        free(atual);
    }

    free(pilha);
}

/* ====================================================================== */
/*                   EXPORTACAO DOT (Graphviz)                             */
/* ====================================================================== */

/* Funcao auxiliar recursiva para escrever nos no formato DOT.
 * Usada apenas para arvores pequenas (N <= 100). */
static void escreverNosDOT(FILE *f, No *no) {
    if (no == NULL) return;

    if (no->esq != NULL) {
        fprintf(f, "    %d -> %d;\n", no->valor, no->esq->valor);
        escreverNosDOT(f, no->esq);
    }

    if (no->dir != NULL) {
        fprintf(f, "    %d -> %d;\n", no->valor, no->dir->valor);
        escreverNosDOT(f, no->dir);
    }
}

void exportarDOT(No *raiz, const char *nomeArquivo) {
    FILE *f = fopen(nomeArquivo, "w");
    if (f == NULL) {
        printf("Erro: nao foi possivel criar arquivo %s\n", nomeArquivo);
        return;
    }

    fprintf(f, "digraph Arvore {\n");
    fprintf(f, "    node [shape=circle, style=filled, fillcolor=lightblue, fontsize=10];\n");
    fprintf(f, "    edge [arrowsize=0.7];\n");

    if (raiz != NULL) {
        escreverNosDOT(f, raiz);
    }

    fprintf(f, "}\n");
    fclose(f);

    printf("         Arquivo DOT gerado: %s\n", nomeArquivo);
}
