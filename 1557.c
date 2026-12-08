/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1557
 * Data: 07/12/2026
 * Objetivo: Construir e imprimir matrizes quadradas de ordem N com potências de 2 e alinhamento dinâmico à direita, usando alocação dinâmica.
 * Dificuldade: Fácil / Média
 * Uso de IA: Ajuda de lógica.
 */

#include <stdio.h>
#include <stdlib.h>

int contar_digitos(int valor) {
    int digitos = 0;
    while (valor > 0) {
        valor /= 10;
        digitos++;
    }
    return digitos;
}

int main() {
    int n;

    while (scanf("%d", &n) == 1 && n != 0) {
        // Alocação dinâmica da matriz N x N
        int **matriz = (int **) malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++) {
            matriz[i] = (int *) malloc(n * sizeof(int));
        }

        // Preenchimento: matriz[i][j] = 2^(i + j)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                matriz[i][j] = 1 << (i + j);
            }
        }

        // O maior valor fica sempre na última posição [n-1][n-1]
        int largura = contar_digitos(matriz[n - 1][n - 1]);

        // Impressão justificada à direita conforme a largura do maior número
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j == 0) {
                    printf("%*d", largura, matriz[i][j]);
                } else {
                    printf(" %*d", largura, matriz[i][j]);
                }
            }
            printf("\n");
        }
        printf("\n");

        // Liberação da memória alocada
        for (int i = 0; i < n; i++) {
            free(matriz[i]);
        }
        free(matriz);
    }

    return 0;
}
