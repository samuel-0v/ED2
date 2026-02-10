#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abb.h"

struct abb {
    char nome[100];
    int id;
    struct abb *esq, *dir;
};

ABB* abb_criar() {
    return NULL;
}

void abb_inserir(ABB** raiz, char* nome, int id) {
    if (*raiz == NULL) {
        *raiz = (ABB*)malloc(sizeof(ABB));
        strcpy((*raiz)->nome, nome);
        (*raiz)->id = id;
        (*raiz)->esq = (*raiz)->dir = NULL;
    } else if (strcmp(nome, (*raiz)->nome) < 0) {
        abb_inserir(&(*raiz)->esq, nome, id);
    } else {
        abb_inserir(&(*raiz)->dir, nome, id);
    }
}

void abb_remover(ABB** raiz, char* nome) {
    if (*raiz == NULL) return;

    if (strcmp(nome, (*raiz)->nome) < 0) {
        abb_remover(&(*raiz)->esq, nome);
    } else if (strcmp(nome, (*raiz)->nome) > 0) {
        abb_remover(&(*raiz)->dir, nome);
    } else {
        // Nó encontrado
        if ((*raiz)->esq == NULL) {
            ABB* temp = (*raiz)->dir;
            free(*raiz);
            *raiz = temp;
        } else if ((*raiz)->dir == NULL) {
            ABB* temp = (*raiz)->esq;
            free(*raiz);
            *raiz = temp;
        } else {
            // Nó com dois filhos
            ABB* temp = (*raiz)->dir;
            while (temp->esq != NULL) temp = temp->esq; // Encontrar o menor da subárvore direita
            strcpy((*raiz)->nome, temp->nome);
            (*raiz)->id = temp->id;
            abb_remover(&(*raiz)->dir, temp->nome); // Remover o nó duplicado
        }
    }
}

// Implementação da busca de nome por ID
char* abb_buscar_nome_por_id(ABB* raiz, int id) {
    if (raiz == NULL) return NULL;
    if (raiz->id == id) return raiz->nome;

    char* nome_esq = abb_buscar_nome_por_id(raiz->esq, id);
    if (nome_esq != NULL) return nome_esq;

    return abb_buscar_nome_por_id(raiz->dir, id);
}

int abb_buscar_id(ABB* raiz, char* nome) {
    if (raiz == NULL) return -1;
    int comp = strcmp(nome, raiz->nome);
    if (comp == 0) return raiz->id;
    else if (comp < 0) return abb_buscar_id(raiz->esq, nome);
    else return abb_buscar_id(raiz->dir, nome);
}

int abb_buscar(ABB* raiz, char* nome) {
    return abb_buscar_id(raiz, nome);
}

void abb_percurso_em_ordem(ABB* raiz) {
    if (raiz != NULL) {
        abb_percurso_em_ordem(raiz->esq);
        printf("Local: %s (ID: %d)\n", raiz->nome, raiz->id);
        abb_percurso_em_ordem(raiz->dir);
    }
}

void abb_liberar(ABB* raiz) {
    if (raiz != NULL) {
        abb_liberar(raiz->esq);
        abb_liberar(raiz->dir);
        free(raiz);
    }
}