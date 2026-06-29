#ifndef SISTEMA_LINEAR_H
#define SISTEMA_LINEAR_H

#include "matriz.h"

// Classifica o sistema em SPD, SPI ou SI e extrai a solucao.
void analisarSistemaLinear(Matriz *m);

// Verifica injetividade/sobrejetividade/bijetividade (matriz aumentada).
void analisarFuncaoLinear(Matriz *m);

// Mesma analise para matriz pura (transformacao, sem coluna de resultado).
void analisarFuncaoLinearPura(Matriz *m);

#endif