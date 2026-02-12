#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema_locais.h"

struct sistema_locais {
    ABB* abb;
    Grafo* grafo;
    int proximo_id;
};

SistemaLocais* sistema_criar() {
    SistemaLocais* s = malloc(sizeof(SistemaLocais));
    if (!s) return NULL;
    s->abb = abb_criar();
    s->grafo = grafo_criar();
    s->proximo_id = 0;
    return s;
}

void sistema_inserir_local(SistemaLocais* s, const char* nome) {
    if (!s || !nome) return;
    if (abb_buscar_id(s->abb, (char*)nome) != -1) return; 
    abb_inserir(&s->abb, (char*)nome, s->proximo_id);
    int resultado = grafo_inserir_vertice(s->grafo, s->proximo_id);
    s->proximo_id++;
}

void sistema_inserir_caminho(SistemaLocais* s, const char* nome1, const char* nome2, float peso) {
    if (!s || !nome1 || !nome2) return;
    int id1 = abb_buscar_id(s->abb, (char*)nome1);
    int id2 = abb_buscar_id(s->abb, (char*)nome2);
    if (id1 == -1 || id2 == -1) return;
    grafo_inserir_aresta(s->grafo, id1, id2, peso);
}

void sistema_inserir_caminho_por_id(SistemaLocais* s, int id1, int id2, float peso) {
    if (!s || id1 < 0 || id2 < 0) return;
    grafo_inserir_aresta(s->grafo, id1, id2, peso);
}

void sistema_remover_caminho(SistemaLocais* s, const char* nome1, const char* nome2) {
    if (!s || !nome1 || !nome2) return;
    int id1 = abb_buscar_id(s->abb, (char*)nome1);
    int id2 = abb_buscar_id(s->abb, (char*)nome2);
    if (id1 == -1 || id2 == -1) return;
    grafo_remover_aresta(s->grafo, id1, id2);
}

void sistema_remover_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0) return;
    grafo_remover_aresta(s->grafo, id1, id2);
}

void sistema_remover_local(SistemaLocais* s, const char* nome) {
    if (!s || !nome) return;
    int id = abb_buscar_id(s->abb, (char*)nome);
    if (id == -1) return;
    grafo_remover_vertice(s->grafo, id);
    // Remover do ABB não implementado (complexo)
}
void sistema_remover_local_por_id(SistemaLocais* s, int id) {
    if (!s || id < 0) return;
    grafo_remover_vertice(s->grafo, id);
    // Remover do ABB não implementado (complexo)
}

int sistema_buscar_id(SistemaLocais* s, const char* nome) {
    if (!s || !nome) return -1;
    return abb_buscar_id(s->abb, (char*)nome);
}

char* sistema_buscar_nome(SistemaLocais* s, int id) {
    if (!s) return NULL;
    return abb_buscar_nome_por_id(s->abb, id);
}

void sistema_liberar(SistemaLocais* s) {
    if (!s) return;
    abb_liberar(s->abb);
    grafo_liberar(s->grafo);
    free(s);
}

void sistema_imprimir_locais(SistemaLocais* s) {
    if (!s) return;
    printf("Locais cadastrados:\n");
    abb_percurso_em_ordem(s->abb);
}


void sistema_imprimir_mapa(SistemaLocais* s) {
    if (!s) return;
    grafo_imprimir_adjacencias(s->grafo);
}

int sistema_calcular_menor_caminho(SistemaLocais* s, const char* nome1, const char* nome2) {
    if (!s || !nome1 || !nome2) return 0;
    int id1 = abb_buscar_id(s->abb, (char*)nome1);
    int id2 = abb_buscar_id(s->abb, (char*)nome2);
    if (id1 == -1 || id2 == -1) return 0;

    int resultado = grafo_dijkstra(s->grafo, id1, id2);

    return resultado;
}

int sistema_calcular_menor_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0) return 0;

    int resultado = grafo_dijkstra(s->grafo, id1, id2);
    
    return resultado;
}

int sistema_calcular_agm(SistemaLocais* s) {
    if (!s) return 0;
    return grafo_prim(s->grafo);
}


