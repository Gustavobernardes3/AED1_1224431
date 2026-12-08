/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1069
 * Data: 07/12/2026
 * Objetivo: Contar a quantidade de diamantes ("<>") extraídos de uma expressão usando pilha encadeada.
 * Dificuldade: Fácil / Média
 * Uso de IA: Utilizada para geração e revisão da estrutura do código.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char simbolo;
    struct No *prox;
} No;

void empilhar(No **topo, char c) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo != NULL) {
        novo->simbolo = c;
        novo->prox = *topo;
        *topo = novo;
    }
}

int desempilhar(No **topo) {
    if (*topo == NULL) {
        return 0;
    }
    No *remover = *topo;
    *topo = remover->prox;
    free(remover);
    return 1;
}

void liberar_pilha(No **topo) {
    while (*topo != NULL) {
        desempilhar(topo);
    }
}

int main() {
    int n;
    char linha[1005];

    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        scanf("%s", linha);
        No *topo = NULL;
        int diamantes = 0;

        for (int i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == '<') {
                empilhar(&topo, '<');
            } else if (linha[i] == '>') {
                if (desempilhar(&topo)) {
                    diamantes++;
                }
            }
        }

        printf("%d\n", diamantes);
        liberar_pilha(&topo);
    }

    return 0;
}
