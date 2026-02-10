#ifndef SISTEMA_LOCAIS_H
#define SISTEMA_LOCAIS_H

#include "abb.h"
#include "grafo.h"

typedef struct sistema_locais SistemaLocais;

SistemaLocais* sistema_criar();
void sistema_inserir_local(SistemaLocais* s, const char* nome);
void sistema_inserir_aresta(SistemaLocais* s, const char* nome1, const char* nome2, float peso);
int sistema_buscar_id(SistemaLocais* s, const char* nome);
char* sistema_buscar_nome(SistemaLocais* s, int id);
void sistema_liberar(SistemaLocais* s);
void sistema_remover_local(SistemaLocais* s, const char* nome);
void sistema_remover_local_por_id(SistemaLocais* s, int id);
void sistema_remover_aresta(SistemaLocais* s, const char* nome1, const char* nome2);
void sistema_remover_aresta_por_id(SistemaLocais* s, int id1, int id2);
void sistema_inserir_aresta_por_id(SistemaLocais* s, int id1, int id2, float peso);
int sistema_calcular_menor_caminho(SistemaLocais* s, const char* nome1, const char* nome2);
int sistema_calcular_agm(SistemaLocais* s);
void sistema_imprimir_locais(SistemaLocais* s);
void sistema_imprimir_grafo(SistemaLocais* s);


#endif // SISTEMA_LOCAIS_H
