#ifndef GAUSS_H
#define GAUSS_H

#include "matriz.h"

// Escalona a matriz (Gauss-Jordan). colunasProcessar define quantas colunas
// processar: sistema usa colunas-1 (ignora resultado), matriz pura usa colunas.
void escalonarGaussJordan(Matriz *m, int colunasProcessar);

// Posto para matriz aumentada (ignora a ultima coluna, o resultado).
int calcularPosto(Matriz *m);

// Posto para matriz pura (considera todas as colunas).
int calcularPostoPuro(Matriz *m);

#endif