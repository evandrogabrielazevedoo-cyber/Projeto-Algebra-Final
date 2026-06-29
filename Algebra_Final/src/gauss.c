#include <stdio.h>
#include <math.h>
#include "../include/gauss.h"

#define EPSILON 1e-9  // margem de erro: double quase nunca zera perfeitamente

// Eliminacao de Gauss-Jordan com pivotamento parcial.
void escalonarGaussJordan(Matriz *m, int colunasProcessar) {
    int r = 0;  // linha do pivo atual

    for (int c = 0; c < colunasProcessar && r < m->linhas; c++) {

        // Pivotamento parcial: acha a linha com maior pivo em modulo.
        int max_i = r;
        for(int i = r + 1; i < m->linhas; i++){
            if(fabs(m->dados[i][c]) > fabs(m->dados[max_i][c])) {
                max_i = i;
            }
        }

        // Se o pivo e praticamente zero, pula esta coluna.
        if(fabs(m->dados[max_i][c]) < EPSILON) {
            continue;
        }

        // Troca de linhas, copiando valor por valor (matriz de tamanho fixo).
        if(max_i != r){
            for(int j = 0; j < m->colunas; j++){
                double temp = m->dados[r][j];
                m->dados[r][j] = m->dados[max_i][j];
                m->dados[max_i][j] = temp;
            }
        }

        // Normaliza a linha do pivo dividindo pelo valor do pivo.
        double pivo = m->dados[r][c];
        for (int j = c; j < m->colunas; j++) {
            m->dados[r][j] /= pivo;
        }

        // Zera os outros elementos da coluna (acima e abaixo do pivo).
        for(int i = 0; i < m->linhas; i++) {
            if (i != r) {
                double fator = m->dados[i][c];
                for(int j = c; j < m->colunas; j++) {
                    m->dados[i][j] -= fator * m->dados[r][j];
                }
            }
        }
        r++;
    }
}

// Posto da matriz aumentada: conta linhas nao-nulas ignorando a coluna de resultado.
int calcularPosto(Matriz *m){
    int posto = 0;
    for(int i = 0; i < m->linhas; i++){
        for(int j = 0; j < m->colunas - 1; j++){
            if(fabs(m->dados[i][j]) > EPSILON) {
                posto++;
                break;
            }
        }
    }
    return posto;
}

// Posto da matriz pura: conta linhas nao-nulas considerando todas as colunas.
int calcularPostoPuro(Matriz *m){
    int posto = 0;
    for(int i = 0; i < m->linhas; i++){
        for(int j = 0; j < m->colunas; j++){
            if(fabs(m->dados[i][j]) > EPSILON) {
                posto++;
                break;
            }
        }
    }
    return posto;
}