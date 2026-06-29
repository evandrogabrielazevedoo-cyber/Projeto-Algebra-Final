#ifndef PARSER_H
#define PARSER_H

#include "matriz.h"

// Le uma equacao de sistema (com '=') para uma linha da matriz aumentada.
void lerEquacaoParaMatriz(char *equacao, Matriz *m, int linha);

// Le uma matriz pura numero por numero (para autovalores/diagonalizacao).
void lerMatrizPura(Matriz *m);

// Le uma componente de transformacao (ex: '3x - 2y') para uma linha da matriz.
void lerComponente(char *texto, Matriz *m, int linha);

#endif