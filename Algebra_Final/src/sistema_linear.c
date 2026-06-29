#include <stdio.h>
#include <math.h>
#include "../include/sistema_linear.h"
#include "../include/gauss.h"

#define EPSILON 1e-9

// Classifica o sistema (SPD/SPI/SI) e mostra a solucao quando houver.
void analisarSistemaLinear(Matriz *m){
    int posto = calcularPosto(m);
    int vars = m->colunas - 1;
    int si = 0;  // marca se o sistema e impossivel

    // Procura linha do tipo 0 = k (impossivel).
    for(int i = 0; i < m->linhas; i++){
        int linha_nula = 1;
        for(int j = 0; j < vars; j++) {
            if (fabs(m->dados[i][j]) > EPSILON) { linha_nula = 0; break; }
        }
        if (linha_nula && fabs(m->dados[i][vars]) > EPSILON) { si = 1; break; }
    }

    printf("\n--- Analise do Sistema ---\n");

    if (si) {
        printf("Classificacao: SI (Sistema Impossivel)\n");
    } else if (posto == vars) {
        printf("Classificacao: SPD (Sistema Possivel e Determinado)\n");
        printf("Solucao:\n");
        for(int i = 0; i < vars; i++){
            printf("  x%d = %.2f\n", i + 1, m->dados[i][vars]);
        }
    } else {
        printf("Classificacao: SPI (Sistema Possivel e Indeterminado)\n");
        printf("Variaveis livres: %d\n", vars - posto);
    }
}

// Analisa a transformacao a partir da matriz aumentada (dominio = colunas - 1).
void analisarFuncaoLinear(Matriz *m){
    int posto = calcularPosto(m);
    int dim_dominio = m->colunas - 1;
    int dim_contradominio = m->linhas;

    printf("\n--- Propriedades da Transformacao Linear ---\n");

    int injetora = (posto == dim_dominio);
    int sobrejetora = (posto == dim_contradominio);

    printf(injetora ? "- Injetora: Sim (nucleo so tem o vetor nulo)\n"
                    : "- Injetora: Nao\n");
    printf(sobrejetora ? "- Sobrejetora: Sim (imagem preenche o contradominio)\n"
                       : "- Sobrejetora: Nao\n");
    printf((injetora && sobrejetora) ? "- Bijetora: Sim\n" : "- Bijetora: Nao\n");
}

// Analisa a transformacao a partir de matriz pura (dominio = colunas).
// Aplica o teorema do nucleo e da imagem: dominio = posto + nulidade.
void analisarFuncaoLinearPura(Matriz *m){
    int posto = calcularPostoPuro(m);
    int dim_dominio = m->colunas;
    int dim_contradominio = m->linhas;

    printf("\n--- Propriedades da Transformacao Linear ---\n");
    printf("Dominio: R^%d  ->  Contradominio: R^%d\n", dim_dominio, dim_contradominio);
    printf("Posto (dimensao da imagem): %d\n", posto);
    printf("Dimensao do nucleo: %d\n", dim_dominio - posto);

    int injetora = (posto == dim_dominio);
    int sobrejetora = (posto == dim_contradominio);

    printf(injetora ? "- Injetora: Sim (nucleo so tem o vetor nulo)\n"
                    : "- Injetora: Nao\n");
    printf(sobrejetora ? "- Sobrejetora: Sim (imagem preenche o contradominio)\n"
                       : "- Sobrejetora: Nao\n");
    printf((injetora && sobrejetora) ? "- Bijetora: Sim\n" : "- Bijetora: Nao\n");
}