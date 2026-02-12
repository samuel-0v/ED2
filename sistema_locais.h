#include "abb.h"
#include "grafo.h"

typedef struct sistema_locais SistemaLocais;


SistemaLocais* sistema_criar();

void sistema_inserir_local(SistemaLocais* s,  char* nome);
void sistema_inserir_caminho(SistemaLocais* s,  char* nome1,  char* nome2, float peso);
void sistema_inserir_caminho_por_id(SistemaLocais* s, int id1, int id2, float peso);

void sistema_remover_caminho(SistemaLocais* s,  char* nome1,  char* nome2);
void sistema_remover_caminho_por_id(SistemaLocais* s, int id1, int id2);
void sistema_remover_local(SistemaLocais* s,  char* nome);
void sistema_remover_local_por_id(SistemaLocais* s, int id);

int sistema_buscar_id(SistemaLocais* s,  char* nome);
char* sistema_buscar_nome(SistemaLocais* s, int id);

void sistema_imprimir_locais(SistemaLocais* s);
void sistema_imprimir_mapa(SistemaLocais* s);

void sistema_calcular_menor_caminho(SistemaLocais* s,  char* nome1,  char* nome2);
void sistema_calcular_menor_caminho_por_id(SistemaLocais* s, int id1, int id2);

void sistema_calcular_agm(SistemaLocais* s);

void sistema_liberar(SistemaLocais* s);

void exibir_menu();
void exibir_menu_expandido();
int menu_expandido(SistemaLocais* s);
void ler_arquivo(SistemaLocais* s, const char* nome_arquivo);


