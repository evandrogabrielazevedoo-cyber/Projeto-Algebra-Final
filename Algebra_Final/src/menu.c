#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/menu.h"
#include "../include/matriz.h"
#include "../include/parser.h"
#include "../include/gauss.h"
#include "../include/sistema_linear.h"
#include "../include/espaco_vetorial.h"
#include "../include/autovalores.h"
#include "../include/diagonalizacao.h"
#include "../include/base.h"

// Le um numero inteiro do usuario (fgets + atoi, evita o bug do scanf).
int lerInteiro() {
    char buffer[16];
    fgets(buffer, sizeof(buffer), stdin);
    return atoi(buffer);
}

// Valida se as dimensoes estao entre 1 e MAX.
int dimensoesValidas(int linhas, int colunas) {
    if (linhas < 1 || colunas < 1) {
        printf("\n[!] Erro: dimensoes devem ser pelo menos 1.\n");
        return 0;
    }
    if (linhas > MAX || colunas > MAX) {
        printf("\n[!] Erro: dimensao maxima suportada e %d x %d.\n", MAX, MAX);
        return 0;
    }
    return 1;
}

// Le as equacoes digitadas no terminal para dentro da matriz.
void lerEquacoesDoTerminal(Matriz *m) {
    char linha[256];
    printf("\n[*] Digite as %d equacoes do sistema:\n", m->linhas);
    for (int i = 0; i < m->linhas; i++) {
        printf("\tEq %d: ", i + 1);
        fgets(linha, sizeof(linha), stdin);
        linha[strcspn(linha, "\n")] = 0;
        lerEquacaoParaMatriz(linha, m, i);
    }
}

// Le as componentes digitadas no terminal para dentro da matriz.
void lerComponentesDoTerminal(Matriz *m) {
    char linha[256];
    printf("\n[*] Digite cada componente (ex: 3x - 2y). Variaveis: x, y, z, t\n");
    for (int i = 0; i < m->linhas; i++) {
        printf("\tComponente %d: ", i + 1);
        fgets(linha, sizeof(linha), stdin);
        linha[strcspn(linha, "\n")] = 0;
        lerComponente(linha, m, i);
    }
}

// Le componentes de uma transformacao de um arquivo .txt (uma por linha).
// Retorna 1 se abriu com sucesso, 0 se o arquivo nao foi encontrado.
int lerComponentesDoArquivo(Matriz *m, char *nome) {
    printf("\n[*] Abrindo arquivo '%s' ...\n", nome);
    FILE *arq = fopen(nome, "r");        // abre o arquivo em modo leitura

    if (arq == NULL) {                   // se nao abriu, avisa e sai
        printf("[!] Erro: arquivo '%s' nao encontrado.\n", nome);
        return 0;
    }

    char linha[256];
    int i = 0;
    printf("[+] Lendo componentes:\n");
    // le linha por linha ate acabar o arquivo ou preencher todas as linhas
    while (fgets(linha, sizeof(linha), arq) && i < m->linhas) {
        linha[strcspn(linha, "\n")] = 0;      // remove o \n do final
        printf("\tComponente %d: %s\n", i + 1, linha);
        lerComponente(linha, m, i);           // reusa o parser que ja existe
        i++;
    }

    fclose(arq);                         // sempre fecha o arquivo
    return 1;
}

// Le um sistema (matriz aumentada). Retorna matriz com linhas=0 em caso de erro.
Matriz lerSistemaDoUsuario() {
    printf("Quantidade de equacoes: ");
    int linhas = lerInteiro();
    printf("Quantidade de variaveis (x, y, z...): ");
    int variaveis = lerInteiro();

    // A matriz aumentada tem uma coluna a mais: a do resultado (depois do =).
    int colunas = variaveis + 1;

    Matriz m;
    if (!dimensoesValidas(linhas, colunas)) { m.linhas = 0; return m; }
    m = criarMatriz(linhas, colunas);

    lerEquacoesDoTerminal(&m);
    return m;
}

// Le uma matriz pura (transformacao). Formatos: numero, componentes ou arquivo.
Matriz lerMatrizPuraDoUsuario() {
    printf("Numero de linhas: ");
    int linhas = lerInteiro();
    printf("Numero de colunas: ");
    int colunas = lerInteiro();

    Matriz m;
    if (!dimensoesValidas(linhas, colunas)) { m.linhas = 0; return m; }
    m = criarMatriz(linhas, colunas);

    printf("\nComo deseja digitar?\n");
    printf("\t[1] Numero por numero\n");
    printf("\t[2] Por componentes (ex: 3x - 2y)\n");
    printf("\t[3] Ler componentes de um arquivo .txt\n");
    printf("Opcao: ");
    int formato = lerInteiro();

    if (formato == 2) {
        lerComponentesDoTerminal(&m);
    } else if (formato == 3) {
        char nome[100];
        printf("Nome do arquivo (ex: transf.txt): ");
        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = 0;        // tira o \n do nome
        if (!lerComponentesDoArquivo(&m, nome)) {
            m.linhas = 0;   // sinaliza erro se o arquivo nao abriu
        }
    } else {
        lerMatrizPura(&m);
    }
    return m;
}

// OPCAO 1: resolve o sistema linear completo.
void opcaoSistema() {
    Matriz m = lerSistemaDoUsuario();
    if (m.linhas == 0) return;

    printf("\n--- Matriz Aumentada [A|b] ---\n");
    imprimirMatriz(&m);
    escalonarGaussJordan(&m, m.colunas - 1);
    printf("--- Matriz Escalonada Reduzida ---\n");
    imprimirMatriz(&m);
    analisarSistemaLinear(&m);
}

// OPCAO 2: analisa a transformacao (injetora/sobrejetora/bijetora).
void opcaoTransformacao() {
    printf("\n[*] Uma transformacao T: R^n -> R^m vira uma matriz m x n\n");
    printf("    (linhas = chegada R^m, colunas = saida R^n)\n");

    Matriz m = lerMatrizPuraDoUsuario();
    if (m.linhas == 0) return;

    printf("\n--- Matriz da Transformacao ---\n");
    imprimirMatriz(&m);
    escalonarGaussJordan(&m, m.colunas);
    analisarFuncaoLinearPura(&m);
}

// OPCAO 3: encontra base do nucleo e da imagem.
void opcaoBases() {
    printf("\n[*] Digite a matriz da transformacao (sem coluna de resultado)\n");

    Matriz m = lerMatrizPuraDoUsuario();
    if (m.linhas == 0) return;

    printf("\n--- Matriz ---\n");
    imprimirMatriz(&m);
    escalonarGaussJordan(&m, m.colunas);
    printf("--- Matriz Escalonada Reduzida ---\n");
    imprimirMatriz(&m);
    encontrarBaseImagem(&m);
    encontrarBaseNucleo(&m);
}

// OPCAO 4: calcula autovalores, autovetores e diagonalizacao.
void opcaoAutovalores() {
    printf("\n[*] Autovalores so existem para matrizes QUADRADAS (n x n).\n");

    Matriz m = lerMatrizPuraDoUsuario();
    if (m.linhas == 0) return;

    printf("\n--- Matriz ---\n");
    imprimirMatriz(&m);
    analisarAutovalores(&m);
    analisarDiagonalizacao(&m);
}

// OPCAO 5: roda todas as analises de matriz pura de uma vez.
void opcaoCompleta() {
    printf("\n[*] Analise COMPLETA - informe a matriz uma vez e veja tudo.\n");

    Matriz m = lerMatrizPuraDoUsuario();
    if (m.linhas == 0) return;

    printf("\n========== MATRIZ INFORMADA ==========\n");
    imprimirMatriz(&m);

    Matriz copia = m;
    escalonarGaussJordan(&copia, copia.colunas);

    printf("\n========== TRANSFORMACAO LINEAR ==========");
    analisarFuncaoLinearPura(&copia);

    printf("\n========== BASES ==========");
    encontrarBaseImagem(&copia);
    encontrarBaseNucleo(&copia);

    printf("\n========== AUTOVALORES ==========");
    analisarAutovalores(&m);

    printf("\n========== DIAGONALIZACAO ==========");
    analisarDiagonalizacao(&m);
}

// OPCAO 6: verifica se um conjunto de vetores e base.
void opcaoBase() {
    printf("\n[*] Verificar se um conjunto de vetores e base.\n");
    printf("    Cada vetor e uma LINHA. As colunas sao as coordenadas.\n");
    printf("Quantos vetores? ");
    int qtd = lerInteiro();
    printf("Dimensao do espaco (2 para R^2, 3 para R^3): ");
    int dim = lerInteiro();

    if (!dimensoesValidas(qtd, dim)) return;

    Matriz m = criarMatriz(qtd, dim);
    printf("\n[*] Digite os vetores (numero por numero):\n");
    lerMatrizPura(&m);

    printf("\n--- Vetores informados ---\n");
    imprimirMatriz(&m);

    verificarBase(&m, dim);
}

// Menu principal: mostra as opcoes e chama a funcao escolhida.
void menuPrincipal() {
    int opcao = -1;
    while (opcao != 0) {
        printf("\n==================================================\n");
        printf("        SISTEMA DE ALGEBRA LINEAR EM C\n");
        printf("==================================================\n");
        printf("  [1] Resolver Sistema Linear\n");
        printf("  [2] Analisar Transformacao (injetora/sobrejetora)\n");
        printf("  [3] Bases (nucleo e imagem)\n");
        printf("  [4] Autovalores, Autovetores e Diagonalizacao\n");
        printf("  [5] Analise COMPLETA (faz tudo)\n");
        printf("  [6] Verificar se e Base\n");
        printf("  [0] Sair\n");
        printf("--------------------------------------------------\n");
        printf("Escolha uma opcao: ");

        opcao = lerInteiro();

        switch (opcao) {
            case 1: opcaoSistema();        break;
            case 2: opcaoTransformacao();  break;
            case 3: opcaoBases();          break;
            case 4: opcaoAutovalores();    break;
            case 5: opcaoCompleta();       break;
            case 6: opcaoBase();           break;
            case 0: printf("\n[*] Encerrando o programa. Ate logo!\n"); break;
            default: printf("\n[!] Opcao invalida. Tente novamente.\n"); break;
        }
    }
}
