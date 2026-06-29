#include <stdio.h>
#include "../include/base.h"
#include "../include/gauss.h"

// Verifica se um conjunto de vetores e base de R^dim_espaco.
// Os vetores sao as LINHAS da matriz m.
void verificarBase(Matriz *m, int dim_espaco) {
    int qtd_vetores = m->linhas;

    printf("\n--- Verificacao de Base ---\n");
    printf("Quantidade de vetores: %d\n", qtd_vetores);
    printf("Dimensao do espaco R^%d\n", dim_espaco);

    // Escalona para descobrir o posto (numero de vetores L.I.)
    escalonarGaussJordan(m, m->colunas);
    int posto = calcularPostoPuro(m);

    printf("Vetores linearmente independentes (posto): %d\n", posto);

    // Condicao 1: quantidade de vetores tem que bater com a dimensao
    if (qtd_vetores != dim_espaco) {
        printf("\nNAO e base.\n");
        if (qtd_vetores < dim_espaco) {
            printf("Motivo: vetores de menos (precisa de %d para gerar R^%d).\n",
                   dim_espaco, dim_espaco);
            printf("No maximo geram um subespaco de dimensao %d.\n", posto);
        } else {
            printf("Motivo: vetores demais (R^%d so precisa de %d).\n",
                   dim_espaco, dim_espaco);
            if (posto == dim_espaco) {
                printf("Eles GERAM o espaco, mas sao L.D. (existe subconjunto que e base).\n");
            }
        }
        return;
    }

    // Condicao 2: com a quantidade certa, precisa ser tudo L.I.
    if (posto == dim_espaco) {
        printf("\nE BASE de R^%d (quantidade certa e todos L.I.).\n", dim_espaco);
    } else {
        printf("\nNAO e base.\n");
        printf("Motivo: os vetores sao linearmente dependentes (posto %d < %d).\n",
               posto, dim_espaco);
    }
}