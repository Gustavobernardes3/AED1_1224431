/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1548
 * Data: 07/12/2026
 * Objetivo: Ordenar as notas dos alunos em ordem decrescente e contar quantos mantiveram suas posições originais na fila.
 * Dificuldade: Fácil
 * Uso de IA: Ajuda de lógica.
 */

#include <stdio.h>
#include <stdlib.h>

int comparar_decrescente(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

int main() {
    int n, m;

    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        scanf("%d", &m);

        int *original = (int *) malloc(m * sizeof(int));
        int *ordenada = (int *) malloc(m * sizeof(int));

        for (int i = 0; i < m; i++) {
            scanf("%d", &original[i]);
            ordenada[i] = original[i];
        }

        qsort(ordenada, m, sizeof(int), comparar_decrescente);

        int nao_trocaram = 0;
        for (int i = 0; i < m; i++) {
            if (original[i] == ordenada[i]) {
                nao_trocaram++;
            }
        }

        printf("%d\n", nao_trocaram);

        free(original);
        free(ordenada);
    }

    return 0;
}
