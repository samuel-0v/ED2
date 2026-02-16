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
            break; 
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
            break;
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

    while (atual && atual->id != v) {
        anterior = atual;
        atual = atual->prox;
    }

    if (!atual) return 0;

    Aresta* a = atual->arestas;
    while (a) {
        int destino = a->id_destino;

        a = a->prox;
        grafo_remover_aresta(g, v, destino);
    }

    if (anterior)
        anterior->prox = atual->prox;
    else
        g->vertices = atual->prox;

    free(atual);
    g->num_vertices--;
    if(v == g->maior_id) {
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

void grafo_imprimir_adjacencias(Grafo* g, char** nomes, int max_nomes) {
    if (!g || g->vertices == NULL) {
        printf("Grafo vazio ou inexistente.\n");
        return;
    }

    printf("\n========================================\n");
    printf("         ROTAS DIRETAS (GRAFO)          \n");
    printf("========================================\n\n");
    Vertice* v = g->vertices;
    while (v != NULL) {
        const char* nome_v = (nomes && v->id < max_nomes && nomes[v->id]) ? nomes[v->id] : "???";
        printf("  [%s] (ID: %d)\n", nome_v, v->id);
        Aresta* a = v->arestas;
        if (!a) {
            printf("     (sem conexoes)\n");
        }
        while (a != NULL) {
            const char* nome_dest = (nomes && a->id_destino < max_nomes && nomes[a->id_destino]) ? nomes[a->id_destino] : "???";
            printf("     |-- %.1f km --> %s\n", a->peso, nome_dest);
            a = a->prox;
        }
        printf("\n");
        v = v->prox;
    }
    printf("========================================\n");
}

// Algoritmo de Dijkstra para o menor caminho
int grafo_dijkstra(Grafo* g, int inicio_id, int destino_id, char** nomes, int max_nomes) {
    if (!g || inicio_id < 0 || destino_id < 0) return 0;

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

        for (int v = 0; v < m; v++) {
            if (!visitado[v] && dist[v] < min) {
                min = dist[v];
                u = v;
            }
        }

        if (u == -1 || u == destino_id) break;
        visitado[u] = 1;

        Vertice* vtx = vertice_buscar(g, u);
        if (!vtx) continue;

        Aresta* adj = vtx->arestas;
        while (adj) {
            int v_idx = adj->id_destino; 
            if (v_idx != -1 && dist[u] + adj->peso < dist[v_idx]) {
                dist[v_idx] = dist[u] + adj->peso;
                ant[v_idx] = u;
            }
            adj = adj->prox;
        }
    }

    if (dist[destino_id] == FLT_MAX) {
        free(dist);
        free(ant);
        free(visitado);
        return 0;
    } else {
        int* caminho_temp = malloc(m * sizeof(int));
        if (!caminho_temp) {
            free(dist); free(ant); free(visitado);
            return 0;
        }
        int count = 0;
        for (int v = destino_id; v != -1; v = ant[v]) {
            caminho_temp[count++] = v;
        }

        const char* nome_orig = (nomes && inicio_id < max_nomes && nomes[inicio_id]) ? nomes[inicio_id] : "???";
        const char* nome_dest = (nomes && destino_id < max_nomes && nomes[destino_id]) ? nomes[destino_id] : "???";

        printf("\n========================================\n");
        printf("       MENOR CAMINHO (Dijkstra)         \n");
        printf("========================================\n");
        printf("  Origem:  %s\n", nome_orig);
        printf("  Destino: %s\n", nome_dest);
        printf("----------------------------------------\n");
        printf("  Rota encontrada:\n\n");

        for (int i = count - 1; i >= 0; i--) {
            int id = caminho_temp[i];
            const char* nome_id = (nomes && id < max_nomes && nomes[id]) ? nomes[id] : "???";
            printf("    %s\n", nome_id);
            if (i > 0) {
                float custo_trecho = dist[caminho_temp[i - 1]] - dist[caminho_temp[i]];
                printf("      | %.2f km\n", custo_trecho);
                printf("      v\n");
            }
        }

        printf("\n----------------------------------------\n");
        printf("  Custo Total: %.2f km\n", dist[destino_id]);
        printf("========================================\n");

        free(caminho_temp);
    }

    free(dist);
    free(ant);
    free(visitado);

    return 1;
}

int grafo_prim(Grafo* g, char** nomes, int max_nomes) {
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
    }

    pai[g->vertices->id] = g->vertices->id; 

    while (1) {
        primeiro = 1;
        Vertice* v = g->vertices;
        while (v) {
            int v_idx = v->id;
            if (pai[v_idx] != -1) {
                Aresta* a = v->arestas;
                while (a) {
                    int vizinho_idx = a->id_destino;
                    if (vizinho_idx != -1 && pai[vizinho_idx] == -1) {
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
        if (primeiro) break;

        pai[dest] = orig;
        dist[dest] = menorPeso;
    }

    double custo_total = 0;
    int num_arestas = 0;

    //verificar se a AGM é completa (todos os vértices estão conectados)
    for (i = 0; i < NV; i++) {
        if (pai[i] == -1) {
            free(dist);
            free(pai);
            return 0;
        }
    }

    printf("\n========================================\n");
    printf("    ARVORE GERADORA MINIMA (Prim)       \n");
    printf("========================================\n\n");
    printf("  %-3s  %-20s  %-20s  %s\n", "No.", "Origem", "Destino", "Custo");
    printf("  ---  --------------------  --------------------  ------\n");

    for (i = 0; i < NV; i++) {
        if (pai[i] != -1 && pai[i] != i) {
            num_arestas++;
            const char* nome_orig = (nomes && pai[i] < max_nomes && nomes[pai[i]]) ? nomes[pai[i]] : "???";
            const char* nome_dest = (nomes && i < max_nomes && nomes[i]) ? nomes[i] : "???";
            printf("  %-3d  %-20s  %-20s  %.2f\n", num_arestas, nome_orig, nome_dest, dist[i]);
            custo_total += dist[i];
        }
    }

    printf("\n----------------------------------------\n");
    printf("  Arestas na AGM: %d\n", num_arestas);
    printf("  Custo Total:    %.2f km\n", custo_total);
    printf("========================================\n");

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

int grafo_num_vertices(Grafo* g) {
    return g ? g->num_vertices : 0;
}