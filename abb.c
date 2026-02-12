#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abb.h"

struct no {
    char nome[100];
    int id;
    struct no *esq, *dir;
};

// Protótipos das funções auxiliares
static struct no* remove_atual(struct no* atual);

// Criação da ABB
ABB* abb_criar() {
    ABB* raiz = (ABB*)malloc(sizeof(ABB));
    if (raiz)
        *raiz = NULL;
    return raiz;
}

// Inserção na ABB
int abb_inserir(ABB* raiz, char* nome, int id) {
    if (!raiz) return 0;

    struct no* novo = (struct no*)malloc(sizeof(struct no));
    if (!novo) return 0;
    strcpy(novo->nome, nome);
    novo->id = id;
    novo->esq = NULL;
    novo->dir = NULL;

    if(*raiz == NULL) {
        *raiz = novo;
    } 
    else {
        struct no* atual = *raiz;
        struct no* anterior = NULL;

        while (atual) {
            anterior = atual;
            if (strcmp(nome, atual->nome) < 0)
                atual = atual->esq;
            else if (strcmp(nome, atual->nome) > 0)
                atual = atual->dir;
            else {
                free(novo);
                return 0; // Nome já existe
            }
        }

        if (strcmp(nome, anterior->nome) < 0)
            anterior->esq = novo;
        else
            anterior->dir = novo;
    }
    
    return 1;
}


// Remoção da ABB (implementação completa)
static struct no* remove_atual(struct no* atual) {
    struct no *no1, *no2;
    if (atual->esq == NULL) {
        no2 = atual->dir;
        free(atual);
        return no2;
    }
    no1 = atual;
    no2 = atual->esq;
    while (no2->dir != NULL) {
        no1 = no2;
        no2 = no2->dir;
    }
    if (no1 != atual) {
        no1->dir = no2->esq;
        no2->esq = atual->esq;
    }
    no2->dir = atual->dir;
    free(atual);
    return no2;
}

// Remover um nó da ABB
int abb_remover(ABB* raiz, const char* nome) {
    if (!raiz || !nome) return 0;
    struct no* ant = NULL;
    struct no* atual = *raiz;
    while (atual != NULL) {
        int comp = strcmp(nome, atual->nome);
        if (comp == 0) {
            if (atual == *raiz)
                *raiz = remove_atual(atual);
            else {
                if (ant->dir == atual)
                    ant->dir = remove_atual(atual);
                else
                    ant->esq = remove_atual(atual);
            }
            return 1;
        }
        ant = atual;
        if (comp > 0)
            atual = atual->dir;
        else
            atual = atual->esq;
    }
    return 0;
}

// Contar o total de nós na ABB
int abb_total_no(ABB* raiz){
	if (raiz == NULL)
		return 0;
	if (*raiz == NULL)
		return 0;
	int totalNO_esq = abb_total_no(&((*raiz)->esq));
	int totalNO_dir = abb_total_no(&((*raiz)->dir));
	return (totalNO_esq + totalNO_dir + 1);
}

// Buscar nome por ID
char* abb_buscar_nome_por_id(ABB raiz, int id) {
    if (raiz == NULL) return NULL;
    if (raiz->id == id) return raiz->nome;

    char* nome_esq = abb_buscar_nome_por_id(raiz->esq, id);
    if (nome_esq != NULL) return nome_esq;

    return abb_buscar_nome_por_id(raiz->dir, id);
}

// Buscar ID por nome
int abb_buscar_id_por_nome(ABB raiz, char* nome){
	if (raiz == NULL)
		return -1;
	struct no* atual = raiz;
	while (atual != NULL){
        int comp = strcmp(nome, atual->nome);
		if (comp == 0){
			return atual->id;
		}
		if (comp > 0)
			atual = atual->dir;
		else
			atual = atual->esq;
	}
	return -1;
}

// Percurso em ordem da ABB
void abb_percurso_em_ordem(ABB* raiz) {
    if (raiz != NULL && *raiz != NULL) {
        abb_percurso_em_ordem(&((*raiz)->esq));
        printf("    %-25s (ID: %d)\n", (*raiz)->nome, (*raiz)->id);
        abb_percurso_em_ordem(&((*raiz)->dir));
    }
}

// Liberação do nó da ABB
void libera_no(struct no* no){
	if(no == NULL)
		return;
	libera_no(no->esq);
	libera_no(no->dir);
	free(no);
	no = NULL;
}

// Liberação da ABB
void abb_liberar(ABB* raiz){
	if(raiz == NULL)
		return;
	libera_no(*raiz); // libera cada n�
	free(raiz); // libera a raiz
}
