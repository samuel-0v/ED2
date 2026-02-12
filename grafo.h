// Estruturas do grafo (opcional declarar incomplete types aqui)
typedef struct grafo Grafo;

Grafo* grafo_criar();
int grafo_inserir_vertice(Grafo* , int );
int grafo_inserir_aresta(Grafo* , int , int , float );

int grafo_remover_aresta(Grafo* , int , int );
int grafo_remover_vertice(Grafo* , int );

void grafo_imprimir_adjacencias(Grafo*, char** nomes, int max_nomes);

int grafo_dijkstra(Grafo* , int , int, char** nomes, int max_nomes);
int grafo_prim(Grafo* , char** nomes, int max_nomes);

int grafo_num_vertices(Grafo* g);
void grafo_liberar(Grafo* );