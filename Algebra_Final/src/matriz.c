#include <stdio.h>
#include "../include/matriz.h"

// Cria uma matriz de tamanho fixo (na stack, sem malloc) e zera o conteudo.
Matriz criarMatriz(int linhas, int colunas){
    Matriz m;
    m.linhas = linhas;
    m.colunas = colunas;

    for(int i = 0; i < linhas; i++){
        for(int j = 0; j < colunas; j++){
            m.dados[i][j] = 0.0;
        }
    }
    return m;
}

// Imprime a matriz formatada.
void imprimirMatriz(Matriz *m) {
    for(int i = 0; i < m->linhas; i++){
        printf("[");
        for (int j = 0; j < m->colunas; j++){
            printf("%8.2f ", m->dados[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}