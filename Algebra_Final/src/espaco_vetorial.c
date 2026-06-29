#include <stdio.h>
#include <math.h>
#include "../include/espaco_vetorial.h"
#include "../include/gauss.h"

#define EPSILON 1e-9

// Base da imagem: colunas que contem pivo na matriz escalonada.
void encontrarBaseImagem(Matriz *m) {
    int vars = m->colunas;  // matriz pura: todas as colunas sao variaveis
    int linha_atual = 0;

    printf("\n--- Base da Imagem (Espaco Coluna) ---\n");
    printf("Colunas originais com pivo:\n");

    for(int c = 0; c < vars; c++) {
        if(linha_atual < m->linhas && fabs(m->dados[linha_atual][c] - 1.0) < EPSILON){
            printf("- Coluna %d\n", c + 1);
            linha_atual++;
        }
    }
}

// Base do nucleo: resolve Ax = 0 a partir da matriz escalonada.
void encontrarBaseNucleo(Matriz *m) {
    int vars = m->colunas;
    int posto = calcularPostoPuro(m);

    printf("\n--- Base do Nucleo ---\n");

    if(posto == vars) {
        printf("Dimensao: 0\n");
        printf("Nucleo: {0} (so o vetor nulo)\n");
        return;
    }

    int nulidade = vars - posto;
    printf("Dimensao: %d\n", nulidade);
    printf("Vetores do Nucleo:\n");

    // Marca em qual linha esta o pivo de cada coluna (-1 = variavel livre).
    int pivos[MAX];
    for (int i = 0; i < vars; i++) pivos[i] = -1;

    int l = 0;
    for (int c = 0; c < vars; c++) {
        if(l < m->linhas && fabs(m->dados[l][c] - 1.0) < EPSILON) {
            pivos[c] = l;
            l++;
        }
    }

    // Gera um vetor do nucleo para cada variavel livre.
    int v_idx = 1;
    for(int c = 0; c < vars; c++) {
        if(pivos[c] == -1) {  // variavel livre
            printf("  v%d = [ ", v_idx++);
            for(int i = 0; i < vars; i++){
                if(i == c) {
                    printf(" 1.00 ");                          // a propria variavel livre
                } else if (pivos[i] != -1) {
                    int linha_pivo = pivos[i];
                    printf("%5.2f ", -m->dados[linha_pivo][c]); // dependente (inverte sinal)
                } else {
                    printf(" 0.00 ");                          // outras livres zeram
                }
            }
            printf(" ]\n");
        }
    }
}