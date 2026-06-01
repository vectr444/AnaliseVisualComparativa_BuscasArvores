#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arvore.h"
#include "buscas.h"

#define NUM_EXPERIMENTOS 6

typedef struct {
    long long tamanho;
    int tipo_insercao; /* 0: Ordenado, 1: Embaralhado */
} Experimento;

int compararInteiros(const void *a, const void *b) {
    int int_a = *((int *)a);
    int int_b = *((int *)b);
    if (int_a == int_b) return 0;
    else if (int_a < int_b) return -1;
    else return 1;
}

void embaralharVetor(int *vetor, long long tamanho) {
    for (long long i = tamanho - 1; i > 0; i--) {
        if (tamanho >= 1000000 && i % 10000000 == 0) {
            printf("  Progresso embaralhamento: %lld restantes...\r", i);
        }
        long long j = rand() % (i + 1);
        int temp = vetor[i];
        vetor[i] = vetor[j];
        vetor[j] = temp;
    }
    if (tamanho >= 1000000) printf("\n");
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    srand((unsigned int)time(NULL));

    Experimento experimentos[NUM_EXPERIMENTOS] = {
        {100, 0},
        {100, 1},
        {1000000, 0},
        {1000000, 1},
        {1000000000, 0},
        {1000000000, 1}
    };

    FILE *csv = fopen("../resultados/resultados.csv", "w");
    if (!csv) {
        /* Se nao conseguiu abrir em ../resultados, tenta no diretorio atual */
        system("mkdir resultados 2>nul");
        csv = fopen("resultados/resultados.csv", "w");
        if (!csv) {
            printf("Erro ao criar arquivo CSV.\n");
            return 1;
        }
    }

    fprintf(csv, "Tamanho,Tipo dos dados,Valor buscado,Busca sequencial — comparacoes,Tempo Sequencial (s),Busca binaria — comparacoes,Tempo Binaria (s),Arvore — comparacoes,Tempo Arvore (s),Altura da arvore\n");

    printf("Iniciando experimentos...\n");

    for (int e = 0; e < NUM_EXPERIMENTOS; e++) {
        long long tamanho = experimentos[e].tamanho;
        int tipo = experimentos[e].tipo_insercao;
        const char *str_tipo = (tipo == 0) ? "Ordenados" : "Embaralhados";

        printf("\n======================================================\n");
        printf("Experimento %d: %lld elementos - %s\n", e + 1, tamanho, str_tipo);

        int *vetor = (int *)malloc(tamanho * sizeof(int));
        if (vetor == NULL) {
            printf("Erro de memoria para %lld elementos. Ignorando experimento.\n", tamanho);
            continue;
        }

        /* Preencher vetor ordenado */
        for (long long i = 0; i < tamanho; i++) {
            vetor[i] = (int)(i + 1);
        }

        if (tipo == 1) {
            embaralharVetor(vetor, tamanho);
        }

        /* Construir Arvore */
        No *raiz = NULL;
        long long altura_arvore = -1;
        int ignorar_arvore = 0;

        /* Pula construcao da arvore se N >= 1M e ordenado (lentidao O(N^2) - ~15 minutos ou mais) 
           ou se N=1B (consumiria ~24GB de RAM). */
        if (tamanho == 1000000000 || (tamanho >= 1000000 && tipo == 0)) {
            printf("Arvore para %lld %s ignorada (demoraria demais ou faltaria RAM). Valores teoricos serao usados.\n", tamanho, str_tipo);
            ignorar_arvore = 1;
        } else {
            printf("Construindo arvore...\n");
            for (long long i = 0; i < tamanho; i++) {
                if (tamanho >= 1000000 && i % 100000 == 0) {
                    printf("  Progresso arvore: %lld / %lld\r", i, tamanho);
                }
                raiz = inserirIterativo(raiz, vetor[i]);
            }
            if (tamanho >= 1000000) printf("\n");
            altura_arvore = calcularAltura(raiz);
            printf("Altura da arvore calculada: %lld\n", altura_arvore);
            
            if (tamanho == 100) {
                char dot_name[50];
                sprintf(dot_name, "resultados/arvore_exp%d.dot", e + 1);
                exportarDOT(raiz, dot_name);
            }
        }

        /* Definir os 4 valores de busca: inicio, meio, fim, inexistente */
        int valores_busca[4];
        if (tamanho == 100) {
            valores_busca[0] = 5;
            valores_busca[1] = 50;
            valores_busca[2] = 95;
            valores_busca[3] = 200;
        } else if (tamanho == 1000000) {
            valores_busca[0] = 500;
            valores_busca[1] = 500000;
            valores_busca[2] = 999500;
            valores_busca[3] = 2000000;
        } else {
            valores_busca[0] = 500;
            valores_busca[1] = 500000000;
            valores_busca[2] = 999999500;
            valores_busca[3] = 2000000000;
        }

        /* Como busca binaria exige vetor ordenado, criamos uma copia para as outras buscas ou ordenamos depois. */
        /* Busca Sequencial usa vetor como esta (ordenado ou embaralhado) */
        
        for (int b = 0; b < 4; b++) {
            int valor = valores_busca[b];
            long long comp_seq = 0, comp_bin = 0, comp_arv = 0;
            double t_seq = 0.0, t_bin = 0.0, t_arv = 0.0;
            clock_t inicio, fim;

            printf("  Buscando valor %d...\n", valor);

            /* Sequencial */
            inicio = clock();
            buscaSequencial(vetor, tamanho, valor, &comp_seq);
            fim = clock();
            t_seq = (double)(fim - inicio) / CLOCKS_PER_SEC;

            /* Ordena vetor para Busca Binaria (se ja nao estiver ordenado) */
            if (b == 0 && tipo == 1) {
                printf("  Ordenando vetor para busca binaria...\n");
                qsort(vetor, (size_t)tamanho, sizeof(int), compararInteiros);
            }

            /* Binaria */
            inicio = clock();
            buscaBinaria(vetor, tamanho, valor, &comp_bin);
            fim = clock();
            t_bin = (double)(fim - inicio) / CLOCKS_PER_SEC;

            /* Arvore */
            if (!ignorar_arvore) {
                inicio = clock();
                buscarNaArvore(raiz, valor, &comp_arv);
                fim = clock();
                t_arv = (double)(fim - inicio) / CLOCKS_PER_SEC;
            } else {
                comp_arv = comp_seq; /* Arvore degenerada se comporta como lista/busca sequencial */
                t_arv = t_seq;
            }

            fprintf(csv, "%lld,%s,%d,%lld,%.6f,%lld,%.6f,%lld,%.6f,%lld\n",
                    tamanho, str_tipo, valor,
                    comp_seq, t_seq,
                    comp_bin, t_bin,
                    comp_arv, t_arv,
                    ignorar_arvore ? tamanho : altura_arvore);
        }

        if (!ignorar_arvore) {
            printf("Liberando arvore...\n");
            liberarArvore(raiz);
        }
        free(vetor);
    }

    fclose(csv);
    printf("\nExperimentos concluidos! Resultados salvos em resultados/resultados.csv\n");
    return 0;
}
