#ifndef MATRIZ_H
#define MATRIZ_H

#define MAX 10  // tamanho maximo de linhas e colunas

// Estrutura principal da matriz: tamanho fixo, sem alocacao dinamica.
typedef struct {
    int linhas;
    int colunas;
    double dados[MAX][MAX];
} Matriz;

Matriz criarMatriz(int linhas, int colunas);
void imprimirMatriz(Matriz *m);

#endif