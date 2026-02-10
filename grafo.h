// Estruturas do grafo (opcional declarar incomplete types aqui)
typedef struct grafo Grafo;
typedef struct vertice Vertice;
typedef struct aresta Aresta;

// Cria um grafo vazio
Grafo* grafo_criar();
int grafo_inserir_vertice(Grafo* , int );
int grafo_inserir_aresta(Grafo* , int , int , float );

int grafo_remover_aresta(Grafo* , int , int );
int grafo_remover_vertice(Grafo* , int );

void grafo_imprimir_adjacencias(Grafo*);

int grafo_dijkstra(Grafo* , int , int );
int grafo_prim(Grafo* );

void grafo_liberar(Grafo* );