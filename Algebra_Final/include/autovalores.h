#ifndef AUTOVALORES_H
#define AUTOVALORES_H

#include "matriz.h"

// Calcula autovalores 2x2 via Bhaskara. Retorna 2/1/0 (reais/dupla/complexo).
int autovaloresBhaskara(Matriz *m, double *lambda1, double *lambda2);

// Calcula e imprime autovalores e autovetores.
void analisarAutovalores(Matriz *m);

#endif