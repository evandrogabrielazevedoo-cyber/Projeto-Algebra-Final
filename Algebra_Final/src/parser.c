#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/parser.h"
#include "../include/matriz.h"

// Mapeia a letra da variavel para o indice da coluna (x=0, y=1, z=2, t=3).
int coluna_var(char c){
    switch (c){
        case 'x': case 'X': return 0;
        case 'y': case 'Y': return 1;
        case 'z': case 'Z': return 2;
        case 't': case 'T': return 3;
        default: return -1;
    }
}

// Le uma equacao de sistema (ex: '3x + 2y = 5') para a matriz aumentada.
void lerEquacaoParaMatriz(char *equacao, Matriz *m, int linha) {
    int i = 0, sinal = 1, tem_num = 0, lado_dir = 0;
    double val = 0.0;
    int tam = strlen(equacao);

    while (i < tam) {
        char c = equacao[i];

        if (c == ' ') { i++; continue; }

        // O '=' marca que passamos para o lado direito (resultado).
        if (c == '=') { lado_dir = 1; sinal = 1; i++; continue; }

        if (c == '+') { sinal = 1;  i++; continue; }
        if (c == '-') { sinal = -1; i++; continue; }

        // Le um numero (coeficiente).
        if((c >= '0' && c <= '9') || c == '.') {
            char buf[32];
            int b = 0;
            while (i < tam && ((equacao[i] >= '0' && equacao[i] <= '9') || equacao[i] == '.')) {
                buf[b++] = equacao[i++];
            }
            buf[b] = '\0';
            val = atof(buf);
            tem_num = 1;
            continue;
        }

        // Le uma variavel (so do lado esquerdo).
        if ((( c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) && !lado_dir) {
            if (!tem_num) val = 1.0;  // coeficiente implicito (x = 1x)

            int col = coluna_var(c);
            if(col != -1 && col < (m->colunas - 1)) {
                m->dados[linha][col] = val * sinal;
            }
            tem_num = 0; val = 0.0; sinal = 1;
            i++;
            continue;
        }
        i++;
    }
    // O numero que sobrou do lado direito e o resultado (coluna b).
    if (lado_dir && tem_num) {
        m->dados[linha][m->colunas - 1] = val * sinal;
    }
}

// Le uma matriz pura numero por numero (para autovalores/diagonalizacao).
void lerMatrizPura(Matriz *m) {
    printf("\n[*] Digite os elementos da matriz %dx%d:\n", m->linhas, m->colunas);
    for (int i = 0; i < m->linhas; i++) {
        for (int j = 0; j < m->colunas; j++) {
            char buffer[32];
            printf("   elemento [%d][%d]: ", i + 1, j + 1);
            fgets(buffer, sizeof(buffer), stdin);
            m->dados[i][j] = atof(buffer);
        }
    }
}

// Le uma componente de transformacao (ex: '3x - 2y') para uma linha da matriz.
// Como nao tem '=', usa todas as colunas como variaveis.
void lerComponente(char *texto, Matriz *m, int linha) {
    int i = 0, sinal = 1, tem_num = 0;
    double val = 0.0;
    int tam = strlen(texto);

    while (i < tam) {
        char c = texto[i];

        if (c == ' ') { i++; continue; }
        if (c == '+') { sinal = 1;  i++; continue; }
        if (c == '-') { sinal = -1; i++; continue; }

        if ((c >= '0' && c <= '9') || c == '.') {
            char buf[32];
            int b = 0;
            while (i < tam && ((texto[i] >= '0' && texto[i] <= '9') || texto[i] == '.')) {
                buf[b++] = texto[i++];
            }
            buf[b] = '\0';
            val = atof(buf);
            tem_num = 1;
            continue;
        }

        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            if (!tem_num) val = 1.0;
            int col = coluna_var(c);
            if (col != -1 && col < m->colunas) {
                m->dados[linha][col] = val * sinal;
            }
            tem_num = 0; val = 0.0; sinal = 1;
            i++;
            continue;
        }
        i++;
    }
}