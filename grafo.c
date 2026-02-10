#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "grafo.h"
#include "abb.h"

typedef struct aresta {
    int id_destino;         // id do vert de destino
    float peso;             // peso da aresta (custo da rota)
    struct aresta* prox;    // proxima aresta
} Aresta;

typedef struct vertice {
    int id;                 // id do vert o mesmo da abb
    struct vertice* prox;   // proximo vertice
    Aresta* arestas;        // lista das arestas

} Vertice;

struct grafo {
    int num_vertices;       // quantidade de vértices
    int maior_id;           // maior id de vértice (para facilitar alocação de arrays)
    Vertice* vertices;      // lista dos vertices
};


// Protótipos das funções auxiliares
int vertice_existe(Grafo* g, int v);
Vertice* vertice_buscar(Grafo* g, int v);
int aresta_existe(Vertice* v, int v_destino);

// Criação do Grafo com alocação dinâmica
Grafo* grafo_criar() {
    Grafo* g = (Grafo*)malloc(sizeof(Grafo));
    if (!g) return NULL;

    g->num_vertices = 0;
    g->maior_id = -1;
    g->vertices = NULL;
    return g;
}

// Inserção de vértice
int grafo_inserir_vertice(Grafo* g, int id_vertice) {
    if (!g || id_vertice < 0) return 0;

    Vertice* v = malloc(sizeof(Vertice));
    if (!v) return 0;

    v->id = id_vertice;
    v->arestas = NULL;
    v->prox = g->vertices;
    g->vertices = v;

    g->num_vertices++;
    if(id_vertice > g->maior_id) g->maior_id = id_vertice;
    return 1;
}

// Inserção de aresta (bidirecional)
int grafo_inserir_aresta(Grafo* g, int v1, int v2, float peso) {
    if (!g || v1 < 0 || v2 < 0) return 0;

    if (!vertice_existe(g, v1)) {
        if (!grafo_inserir_vertice(g, v1))
            return 0;
    }

    if (!vertice_existe(g, v2)) {
        if (!grafo_inserir_vertice(g, v2))
            return 0;
    }



    Vertice* vtc = vertice_buscar(g, v1);
    if (!vtc) return 0;
    if (aresta_existe(vtc,v2)) return 0;

    // v1 -> v2
    Aresta* nova = (Aresta*) malloc(sizeof(Aresta));
    if (!nova) return 0;
    nova->id_destino = v2;
    nova->peso = peso;
    nova->prox = vtc->arestas;
    vtc->arestas = nova;

    vtc = vertice_buscar(g, v2);
    if (!vtc) return 0;

    // v2 -> v1 (aresta bidirecional)
    nova = (Aresta*) malloc(sizeof(Aresta));
    if (!nova) return 0;
    nova->id_destino = v1;
    nova->peso = peso;
    nova->prox = vtc->arestas;
    vtc->arestas = nova;

    return 1;
}

// Remoção de aresta (bidirecional)
int grafo_remover_aresta(Grafo* g, int v1, int v2) {
    if (!g || v1 < 0 || v2 < 0) return 0;

    int removido1 = 0, removido2 = 0;

    // Remover v1 -> v2
    Vertice* vtc1 = vertice_buscar(g, v1);
    Vertice* vtc2 = vertice_buscar(g, v2);
    if (!vtc1 || !vtc2) return 0;

    Aresta* aux = vtc1->arestas;
    Aresta* ant = NULL;

    while (aux) {
        if (aux->id_destino == v2) {
            if (ant) ant->prox = aux->prox;
            else vtc1->arestas = aux->prox;
            free(aux);
            removido1 = 1;
            break; // aresta removida
        }
        ant = aux;
        aux = aux->prox;
    }

    aux = vtc2->arestas;
    ant = NULL;

    // Remover v2 -> v1
    while (aux) {
        if (aux->id_destino == v1) {
            if (ant) ant->prox = aux->prox;
            else vtc2->arestas = aux->prox;
            free(aux);
            removido2 = 1;
            break; // aresta removida
        }
        ant = aux;
        aux = aux->prox;
    }

    return (removido1 && removido2) ? 1 : 0;
}

// Remoção de vértice (e todas as arestas associadas)
int grafo_remover_vertice(Grafo* g, int v) {
    if (!g || v < 0) return 0;

    Vertice* atual = g->vertices;
    Vertice* anterior = NULL;

    // Procurar o vértice na lista
    while (atual && atual->id != v) {
        anterior = atual;
        atual = atual->prox;
    }

    // Vértice não encontrado
    if (!atual) return 0;


    // Remover todas as arestas ligadas a esse vértice
    Aresta* a = atual->arestas;
    while (a) {
        int destino = a->id_destino;

        a = a->prox; // avança antes de remover
        grafo_remover_aresta(g, v, destino);
    }

    // Remover o vértice da lista de vértices
    if (anterior)
        anterior->prox = atual->prox;
    else
        g->vertices = atual->prox;


    // Liberar memória do vértice
    free(atual);
    g->num_vertices--;
    if(v == g->maior_id) {
        // Atualiza maior_id
        int novo_maior = -1;
        Vertice* aux = g->vertices;
        while (aux) {
            if (aux->id > novo_maior) {
                novo_maior = aux->id;
            }
            aux = aux->prox;
        }
        g->maior_id = novo_maior;
    }

    return 1;
}

// Exibição das listas de adjacências (Item 5 do menu)
void grafo_imprimir_adjacencias(Grafo* g) {
    if (!g || g->vertices == NULL) {
        printf("Grafo vazio ou inexistente.\n");
        return;
    }

    printf("\n--- LISTAS DE ADJACENCIA ---\n");
    Vertice* v = g->vertices;
    while (v != NULL) {
        printf("Local [%d]: ", v->id);
        Aresta* a = v->arestas;
        while (a != NULL) {
            printf("-> %d (Custo: %.1f) ", a->id_destino, a->peso);
            a = a->prox;
        }
        printf("\n");
        v = v->prox;
    }
}

// Algoritmo de Dijkstra para o menor caminho
int grafo_dijkstra(Grafo* g, int inicio_id, int destino_id) {
    if (!g || inicio_id < 0 || destino_id < 0) return 0;


    int n = g->num_vertices;
    int m = g->maior_id + 1; 

    float* dist = malloc(m * sizeof(float));
    int* ant = malloc(m * sizeof(int));
    int* visitado = malloc(m * sizeof(int));

    if (!dist || !ant || !visitado) {
        free(dist);
        free(ant);
        free(visitado);
        return 0;
    }

    for (int i = 0; i < m; i++) {
        dist[i] = FLT_MAX;
        ant[i] = -1;
        visitado[i] = 0;
    }

    dist[inicio_id] = 0;

    for (int i = 0; i < m; i++) {
        int u = -1;
        float min = FLT_MAX;

        // Seleciona vértice não visitado com menor distância
        for (int v = 0; v < m; v++) {
            if (!visitado[v] && dist[v] < min) {
                min = dist[v];
                u = v;
            }
        }

        if (u == -1) break; // todos visitados ou inacessíveis
        visitado[u] = 1;

        int u_id = u; 
        Vertice* vtx = vertice_buscar(g, u_id);
        if (!vtx) continue;

        Aresta* adj = vtx->arestas;
        while (adj) {
            int v_idx = adj->id_destino; // usando o ID diretamente como índice
            if (v_idx != -1 && dist[u] + adj->peso < dist[v_idx]) {
                dist[v_idx] = dist[u] + adj->peso;
                ant[v_idx] = u; // guarda o índice do antecessor
            }
            adj = adj->prox;
        }
    }

    int dest_idx = destino_id;
    if (dist[dest_idx] == FLT_MAX) {
        printf("Nao ha caminho entre %d e %d.\n", inicio_id, destino_id);
    } else {
        printf("Custo da Rota: %.2f\n", dist[dest_idx]);
        printf("Caminho (IDs): ");

        // Imprime caminho do destino até o início usando ant[]
        int *caminho = malloc(n * sizeof(int));
        if (!caminho) {
            free(dist);
            free(ant);
            free(visitado);
            return 0;
        }
        int k = 0;
        for (int i = dest_idx; i != -1; i = ant[i]) {
            caminho[k++] = i;
        }
        for (int i = k-1; i >= 0; i--) printf("%d ", caminho[i]);
        printf("\n");
        free(caminho);
    }

    free(dist);
    free(ant);
    free(visitado);

    return 1;
}

int grafo_prim(Grafo* g) {
    if (!g || g->num_vertices == 0) {
        printf("Grafo vazio ou inexistente.\n");
        return 0;
    }
    int NV = g->maior_id + 1; 
    int i, primeiro, dest = -1, orig = -1;
    double menorPeso;

    double* dist = malloc(NV * sizeof(double));
    int* pai = malloc(NV * sizeof(int));
    if (!dist || !pai) {
        free(dist);
        free(pai);
        return 0;
    }

    for (i = 0; i < NV; i++) {
        pai[i] = -1;
        dist[i] = 0;
    }

    pai[5] = 5; 

    i = 0;//indice par pai e dist do vértice inicial (ID 5)
    while (1) {
        primeiro = 1;
        Vertice* v = g->vertices;
        while (v) {
            int v_idx = v->id; // usando o ID diretamente como índice
            if (pai[v_idx] != -1) { // vértice já inserido
                Aresta* a = v->arestas;
                while (a) {
                    //int vizinho_idx = id_para_indice(g, a->id_destino);
                    int vizinho_idx = a->id_destino; // usando o ID diretamente como índice
                    if (vizinho_idx != -1 && pai[vizinho_idx] == -1) { // não inserido
                        if (primeiro) {
                            primeiro = 0;
                            menorPeso = a->peso;
                            orig = v_idx;
                            dest = vizinho_idx;
                        } else if (menorPeso > a->peso) {
                            menorPeso = a->peso;
                            orig = v_idx;
                            dest = vizinho_idx;
                        }
                    }
                    a = a->prox;
                }
            }
            v = v->prox;
        }
        if (primeiro) break; // grafo desconexo ou todos os vértices inseridos
        //pai[dest] = orig;
        //dist[dest] = menorPeso;
        pai[dest] = orig;
        dist[dest] = menorPeso;
        i++;
    }

    double custo_total = 0;
    printf("Arvore Geradora Minima (Prim):\n");
    for (i = 0; i < NV; i++) {
        if (pai[i] != -1 && pai[i] != i) { // ignora o vértice inicial e os não conectados
            printf("Aresta: %d - %d | Peso: %.2f\n", pai[i], i, dist[i]);
            custo_total += dist[i];
        }
    }
    printf("Custo Total da AGM: %.2f\n", custo_total);

    free(dist);
    free(pai);

    return 1;
}


void grafo_liberar(Grafo* g) {
    if (!g) return;

    Vertice* v = g->vertices;
    while (v) {
        Aresta* a = v->arestas;
        while (a) {
            Aresta* temp_a = a;
            a = a->prox;
            free(temp_a);
        }
        Vertice* temp_v = v;
        v = v->prox;
        free(temp_v);
    }
    free(g);
}


//--------------------------------------- funcoes auxiliares

int vertice_existe(Grafo* g, int v) {
    Vertice* aux = g->vertices;
    while (aux != NULL && aux->id != v) {
        aux = aux->prox;
    }

    return (aux != NULL) ? 1 : 0;
}

Vertice* vertice_buscar(Grafo* g, int v){
    Vertice* aux = g->vertices;
    while (aux != NULL && aux->id != v) {
        aux = aux->prox;
    }

    return aux;
}

int aresta_existe(Vertice* v, int v_destino){
    Aresta* aux = v->arestas;
    while(aux != NULL && aux->id_destino != v_destino){
        aux = aux->prox;
    }

    return (aux != NULL) ? 1 : 0;
}