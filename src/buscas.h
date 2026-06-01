#ifndef BUSCAS_H
#define BUSCAS_H

/* ======================================================================
 * Algoritmos de Busca em Vetor - Interface
 *
 * Todas as funcoes contam comparacoes realizadas para analise.
 * Usa long long para suportar vetores com bilhoes de elementos.
 * ====================================================================== */

/* Busca sequencial em vetor desordenado.
 * Percorre o vetor do inicio ao fim comparando cada elemento.
 * Retorna 1 se encontrou, 0 caso contrario.
 * Armazena o numero de comparacoes em *comparacoes. */
int buscaSequencial(int vetor[], long long tamanho, int valor, long long *comparacoes);

/* Busca binaria em vetor ORDENADO.
 * Divide o vetor ao meio repetidamente.
 * Retorna 1 se encontrou, 0 caso contrario.
 * Armazena o numero de comparacoes em *comparacoes.
 * ATENCAO: o vetor DEVE estar ordenado para funcionar corretamente. */
int buscaBinaria(int vetor[], long long tamanho, int valor, long long *comparacoes);

#endif /* BUSCAS_H */
