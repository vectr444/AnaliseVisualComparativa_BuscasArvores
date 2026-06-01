/*
 * buscas.c - Algoritmos de Busca em Vetor
 *
 * Implementa busca sequencial e busca binaria com contagem
 * de comparacoes para analise comparativa.
 *
 * Usa long long para indices e contadores, permitindo
 * trabalhar com vetores de ate 1 bilhao de elementos.
 */

#include "buscas.h"

/* ====================================================================== */
/*                        BUSCA SEQUENCIAL                                 */
/* ====================================================================== */

/*
 * Percorre o vetor do inicio ao fim, comparando cada elemento.
 * Complexidade: O(N) no pior caso (elemento nao encontrado).
 * Funciona com vetor ordenado ou desordenado.
 */
int buscaSequencial(int vetor[], long long tamanho, int valor, long long *comparacoes) {
    *comparacoes = 0;

    for (long long i = 0; i < tamanho; i++) {
        (*comparacoes)++;
        if (vetor[i] == valor) {
            return 1; /* Encontrado */
        }
    }

    return 0; /* Nao encontrado */
}

/* ====================================================================== */
/*                         BUSCA BINARIA                                   */
/* ====================================================================== */

/*
 * Divide o vetor ao meio repetidamente, descartando a metade
 * onde o valor nao pode estar.
 * Complexidade: O(log N) no pior caso.
 * REQUISITO: o vetor DEVE estar ordenado em ordem crescente.
 */
int buscaBinaria(int vetor[], long long tamanho, int valor, long long *comparacoes) {
    *comparacoes = 0;
    long long esquerda = 0;
    long long direita = tamanho - 1;

    while (esquerda <= direita) {
        long long meio = esquerda + (direita - esquerda) / 2;
        (*comparacoes)++;

        if (vetor[meio] == valor) {
            return 1; /* Encontrado */
        } else if (vetor[meio] < valor) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }

    return 0; /* Nao encontrado */
}
