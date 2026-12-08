/*
 * Disciplina: Algoritmos e Estruturas de Dados 1 (AED1)
 * Autor: Gustavo Bernardes dos Santos
 * Linguagem: C
 * Link do problema: https://judge.beecrowd.com/pt/problems/view/1201
 * Data: 07/12/2026
 * Objetivo: Implementar inserção, busca, remoção (por antecessor) e percursos (infixo, prefixo e posfixo) em uma Árvore Binária de Pesquisa.
 * Dificuldade: Média / Difícil
 * Uso de IA: Ajuda de lógica.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

int primeiro;

No* criar_no(int valor) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo != NULL) {
        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

No* inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        return criar_no(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}

int buscar(No *raiz, int valor) {
    if (raiz == NULL) return 0;
    if (valor == raiz->valor) return 1;
    if (valor < raiz->valor) return buscar(raiz->esq, valor);
    return buscar(raiz->dir, valor);
}

No* encontrar_maximo(No *raiz) {
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz;
}

No* remover(No *raiz, int valor) {
    if (raiz == NULL) return NULL;

    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        if (raiz->esq == NULL) {
            No *temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            No *temp = raiz->esq;
            free(raiz);
            return temp;
        }

        // Substitui pelo maior elemento da subárvore esquerda (antecessor)
        No *antecessor = encontrar_maximo(raiz->esq);
        raiz->valor = antecessor->valor;
        raiz->esq = remover(raiz->esq, antecessor->valor);
    }
    return raiz;
}

void infixa(No *raiz) {
    if (raiz != NULL) {
        infixa(raiz->esq);
        if (!primeiro) printf(" ");
        printf("%d", raiz->valor);
        primeiro = 0;
        infixa(raiz->dir);
    }
}

void prefixa(No *raiz) {
    if (raiz != NULL) {
        if (!primeiro) printf(" ");
        printf("%d", raiz->valor);
        primeiro = 0;
        prefixa(raiz->esq);
        prefixa(raiz->dir);
    }
}

void posfixa(No *raiz) {
    if (raiz != NULL) {
        posfixa(raiz->esq);
        posfixa(raiz->dir);
        if (!primeiro) printf(" ");
        printf("%d", raiz->valor);
        primeiro = 0;
    }
}

void liberar_arvore(No *raiz) {
    if (raiz != NULL) {
        liberar_arvore(raiz->esq);
        liberar_arvore(raiz->dir);
        free(raiz);
    }
}

int main() {
    char cmd[20];
    int val;
    No *raiz = NULL;

    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "I") == 0) {
            scanf("%d", &val);
            raiz = inserir(raiz, val);
        } else if (strcmp(cmd, "P") == 0) {
            scanf("%d", &val);
            if (buscar(raiz, val)) {
                printf("%d existe\n", val);
            } else {
                printf("%d nao existe\n", val);
            }
        } else if (strcmp(cmd, "R") == 0) {
            scanf("%d", &val);
            raiz = remover(raiz, val);
        } else if (strcmp(cmd, "INFIXA") == 0) {
            primeiro = 1;
            infixa(raiz);
            printf("\n");
        } else if (strcmp(cmd, "PREFIXA") == 0) {
            primeiro = 1;
            prefixa(raiz);
            printf("\n");
        } else if (strcmp(cmd, "POSFIXA") == 0) {
            primeiro = 1;
            posfixa(raiz);
            printf("\n");
        }
    }

    liberar_arvore(raiz);
    return 0;
}
