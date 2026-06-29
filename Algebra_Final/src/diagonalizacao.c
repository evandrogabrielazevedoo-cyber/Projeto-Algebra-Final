#include <stdio.h>
#include <math.h>
#include "../include/diagonalizacao.h"
#include "../include/autovalores.h"

#define EPSILON 1e-9

// Decide se a matriz 2x2 e diagonalizavel em R e mostra a matriz diagonal D.
void analisarDiagonalizacao(Matriz *m) {
    printf("\n--- Diagonalizacao ---\n");

    if (m->linhas != m->colunas) {
        printf("[!] Matriz %dx%d nao e quadrada - nao diagonalizavel.\n",
               m->linhas, m->colunas);
        return;
    }

    if (m->linhas != 2) {
        printf("[*] Diagonalizacao implementada apenas para 2x2.\n");
        return;
    }

    double l1, l2;
    int qtd = autovaloresBhaskara(m, &l1, &l2);

    if (qtd == 0) {
        printf("NAO diagonalizavel em R (nao possui autovalores reais).\n");
    } else if (qtd == 2) {
        // Dois autovalores reais distintos -> sempre diagonalizavel.
        printf("Diagonalizavel em R (dois autovalores reais distintos).\n");
        printf("Matriz diagonal D:\n");
        printf("[ %6.2f  %6.2f ]\n", l1, 0.0);
        printf("[ %6.2f  %6.2f ]\n", 0.0, l2);
    } else {
        // Raiz dupla: diagonalizavel so se a matriz ja e multipla da identidade.
        double a = m->dados[0][0], b = m->dados[0][1];
        double c = m->dados[1][0], d = m->dados[1][1];

        if (fabs(b) < EPSILON && fabs(c) < EPSILON && fabs(a - d) < EPSILON) {
            printf("Diagonalizavel em R (ja e multipla da identidade).\n");
            printf("Matriz diagonal D:\n");
            printf("[ %6.2f  %6.2f ]\n", l1, 0.0);
            printf("[ %6.2f  %6.2f ]\n", 0.0, l2);
        } else {
            printf("NAO diagonalizavel em R (autovalor repetido sem autovetores suficientes).\n");
        }
    }
}