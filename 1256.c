/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1256
 * Data: 07/12/2026
 * Objetivo: Implementar uma tabela hash com tratamento de colisões por encadeamento exterior utilizando a função de dispersão x mod M.
 * Dificuldade: Fácil / Média
 * Uso de IA: Ajuda de lógica.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int chave;
    struct No *prox;
} No;

void inserir_fim(No **inicio, int chave) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) return;

    novo->chave = chave;
    novo->prox = NULL;

    if (*inicio == NULL) {
        *inicio = novo;
    } else {
        No *atual = *inicio;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
}

void liberar_tabela(No **tabela, int m) {
    for (int i = 0; i < m; i++) {
        No *atual = tabela[i];
        while (atual != NULL) {
            No *temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }
    free(tabela);
}

int main() {
    int n, m, c, chave;

    if (scanf("%d", &n) != 1) return 0;

    for (int caso = 0; caso < n; caso++) {
        if (caso > 0) {
            printf("\n");
        }

        scanf("%d %d", &m, &c);

        No **tabela = (No **) calloc(m, sizeof(No *));

        for (int i = 0; i < c; i++) {
            scanf("%d", &chave);
            int indice = chave % m;
            inserir_fim(&tabela[indice], chave);
        }

        for (int i = 0; i < m; i++) {
            printf("%d ->", i);
            No *atual = tabela[i];
            while (atual != NULL) {
                printf(" %d ->", atual->chave);
                atual = atual->prox;
            }
            printf(" \\\n");
        }

        liberar_tabela(tabela, m);
    }

    return 0;
}
