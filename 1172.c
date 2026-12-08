/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1172
 * Data: 07/12/2026
 * Objetivo: Ler 10 valores inteiros, substituir valores nulos ou negativos por 1 e exibir o vetor usando exclusivamente ponteiros.
 * Dificuldade: Fácil
 * Uso de IA: Ajuda de lógica.
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *x = (int *) malloc(10 * sizeof(int));
    if (x == NULL) return 0;

    for (int i = 0; i < 10; i++) {
        scanf("%d", x + i);
        if (*(x + i) <= 0) {
            *(x + i) = 1;
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("X%c%d%c = %d\n", 91, i, 93, *(x + i));
    }

    free(x);
    return 0;
}
