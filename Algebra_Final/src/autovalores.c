#include <stdio.h>
#include <math.h>
#include "../include/autovalores.h"

#define EPSILON 1e-9

// Calcula autovalores de uma 2x2 via Bhaskara.
// Retorna: 2 = duas raizes reais, 1 = raiz dupla, 0 = sem raiz real.
int autovaloresBhaskara(Matriz *m, double *lambda1, double *lambda2) {
    double a = m->dados[0][0], b = m->dados[0][1];
    double c = m->dados[1][0], d = m->dados[1][1];

    // Equacao caracteristica: lambda^2 - traco*lambda + det = 0
    double traco = a + d;
    double det   = a * d - b * c;
    double delta = traco * traco - 4 * det;

    if (delta < -EPSILON) {
        return 0;  // raizes complexas
    } else if (fabs(delta) < EPSILON) {
        *lambda1 = *lambda2 = traco / 2.0;  // raiz dupla
        return 1;
    } else {
        double raiz = sqrt(delta);
        *lambda1 = (traco + raiz) / 2.0;
        *lambda2 = (traco - raiz) / 2.0;
        return 2;
    }
}

// Acha e imprime o autovetor de uma 2x2 para um lambda dado.
// Resolve (A - lambda*I)v = 0 usando uma linha do sistema.
void autovetor2x2(Matriz *m, double lambda) {
    double a = m->dados[0][0], b = m->dados[0][1];
    double c = m->dados[1][0], d = m->dados[1][1];
    double vx, vy;

    if (fabs(b) > EPSILON) {        // usa 1a linha: (a-lambda)x + b*y = 0
        vx = b;  vy = -(a - lambda);
    } else if (fabs(c) > EPSILON) { // usa 2a linha: c*x + (d-lambda)y = 0
        vx = -(d - lambda);  vy = c;
    } else {                        // matriz diagonal
        vx = 1;  vy = 0;
    }
    printf("    autovetor (lambda = %.2f): (%.2f, %.2f)\n", lambda, vx, vy);
}

// Calcula e imprime autovalores e autovetores. So matriz quadrada tem autovalor.
void analisarAutovalores(Matriz *m) {
    printf("\n--- Autovalores e Autovetores ---\n");

    if (m->linhas != m->colunas) {
        printf("[!] Matriz %dx%d nao e quadrada - sem autovalores.\n", m->linhas, m->colunas);
        return;
    }

    int n = m->linhas;

    if (n == 2) {
        double l1, l2;
        int qtd = autovaloresBhaskara(m, &l1, &l2);

        if (qtd == 0) {
            printf("Nao possui autovalores reais (raizes complexas).\n");
        } else if (qtd == 1) {
            printf("Autovalor real (raiz dupla): lambda = %.2f\n", l1);
            autovetor2x2(m, l1);
        } else {
            printf("lambda1 = %.2f\n", l1);
            autovetor2x2(m, l1);
            printf("lambda2 = %.2f\n", l2);
            autovetor2x2(m, l2);
        }
    } else {
        printf("[*] Autovalores implementados apenas para matrizes 2x2.\n");
    }
}