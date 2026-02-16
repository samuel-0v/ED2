#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "sistema_locais.h"

struct sistema_locais {
    ABB* abb;
    Grafo* grafo;
    int proximo_id;
};

// Funções auxiliares para mensagens padronizadas
static void msg_erro( char* msg) {
    printf("Erro: %s\n", msg);
}

static void msg_sucesso( char* msg) {
    printf("%s\n", msg);
}

// Função para converter string para maiúscula (para padronização)
static void string_maiuscula(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Constroi array de nomes indexado por ID (para exibição)
static char** construir_mapa_nomes(SistemaLocais* s, int* tam) {
    *tam = s->proximo_id;
    if (*tam <= 0) return NULL;
    char** mapa = malloc(*tam * sizeof(char*));
    if (!mapa) return NULL;
    for (int i = 0; i < *tam; i++) {
        mapa[i] = abb_buscar_nome_por_id(*(s->abb), i);
    }
    return mapa;
}

// Criação do sistema
SistemaLocais* sistema_criar() {
    SistemaLocais* s = malloc(sizeof(SistemaLocais));
    if (!s){
        msg_erro("Falha ao criar o sistema de locais.");
        return NULL;
    }
    s->abb = abb_criar();
    s->grafo = grafo_criar();
    s->proximo_id = 0;
    if (!s->abb || !s->grafo) {
        if (s->abb) abb_liberar(s->abb);
        if (s->grafo) grafo_liberar(s->grafo);
        free(s);
        msg_erro("Falha ao criar o sistema de locais.");
        return NULL;
    }
    msg_sucesso("Sistema de locais criado com sucesso.");
    return s;
}

// Inserção de local
void sistema_inserir_local(SistemaLocais* s, char* nome) {
    if (!s || !nome) {
        msg_erro("Sistema ou nome do local é inválido.");
        return;
    }

    string_maiuscula(nome);

    if (abb_buscar_id_por_nome(*(s->abb), nome) != -1) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Local '%s' já existe.", nome);
        msg_erro(buffer);
        return;
    }
    abb_inserir(s->abb, nome, s->proximo_id);
    int resultado = grafo_inserir_vertice(s->grafo, s->proximo_id);

    if (resultado){
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Local '%s' inserido com sucesso com ID %d.", nome, s->proximo_id);
        msg_sucesso(buffer);
        s->proximo_id++;
    } else {
        abb_remover(s->abb, nome);
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Falha ao inserir o local '%s'.", nome);
        msg_erro(buffer);
    }
}

// Inserção de caminho (aresta)
void sistema_inserir_caminho(SistemaLocais* s,  char* nome1,  char* nome2, float peso) {
    if (!s || !nome1 || !nome2) {
        msg_erro("Sistema ou nomes dos locais são inválidos.");
        return;
    }

    string_maiuscula(nome1);
    string_maiuscula(nome2);

    int id1 = abb_buscar_id_por_nome(*(s->abb), nome1);
    int id2 = abb_buscar_id_por_nome(*(s->abb), nome2);
    if (id1 == -1 || id2 == -1) {
        msg_erro("Um ou ambos os locais não foram encontrados.");
        return;
    }

    int resultado = grafo_inserir_aresta(s->grafo, id1, id2, peso);
    char buffer[128];
    if (resultado) {
        snprintf(buffer, sizeof(buffer), "Caminho entre %s e %s inserido com sucesso.", nome1, nome2);
        msg_sucesso(buffer);
    } else {
        snprintf(buffer, sizeof(buffer), "Falha ao inserir caminho entre %s e %s.", nome1, nome2);
        msg_erro(buffer);
    }
}

// Inserção de caminho por ID
void sistema_inserir_caminho_por_id(SistemaLocais* s, int id1, int id2, float peso) {
    if (!s || id1 < 0 || id2 < 0) {
        msg_erro("Erro: Sistema ou IDs inválidos.");
        return;
    }
    int resultado = grafo_inserir_aresta(s->grafo, id1, id2, peso);
    if (resultado) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Caminho entre %s e %s inserido com sucesso.", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
        msg_sucesso(buffer);
    } else {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Erro: Falha ao inserir caminho entre %s e %s.", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
        msg_erro(buffer);
    }
}

// Remoção de caminho (aresta)
void sistema_remover_caminho(SistemaLocais* s,  char* nome1,  char* nome2) {
    if (!s || !nome1 || !nome2){
        msg_erro("Erro: Sistema ou nomes dos locais são inválidos.");
        return;
    }

    string_maiuscula(nome1);
    string_maiuscula(nome2);
    
    int id1 = abb_buscar_id_por_nome(*(s->abb), (char*)nome1);
    int id2 = abb_buscar_id_por_nome(*(s->abb), (char*)nome2);
    if (id1 == -1 || id2 == -1) {
        msg_erro("Erro: Um ou ambos os locais não foram encontrados.");
        return;
    }
    int resultado = grafo_remover_aresta(s->grafo, id1, id2);
    if(resultado) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Caminho entre %s e %s removido com sucesso.", nome1, nome2);
        msg_sucesso(buffer);
    } else {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Falha ao remover caminho entre %s e %s. Verifique se os IDs existem e se o caminho existe.", nome1, nome2);
        msg_erro(buffer);
    }
}

// Remoção de caminho (aresta) por ID
void sistema_remover_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0){
        msg_erro("Erro: Sistema ou IDs inválidos.");
        return;
    }
    int resultado = grafo_remover_aresta(s->grafo, id1, id2);
    if(resultado) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Caminho entre %s e %s removido com sucesso.", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
        msg_sucesso(buffer);
    } else {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Falha ao remover caminho entre %s e %s. Verifique se os IDs existem e se o caminho existe.", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
        msg_erro(buffer);
    }
}

// Remoção de local (vértice) por nome
void sistema_remover_local(SistemaLocais* s,  char* nome) {
    if (!s || !nome){
        msg_erro("Erro: Sistema ou nome do local é inválido.");
        return;
    }

    string_maiuscula(nome);

    int id = abb_buscar_id_por_nome(*(s->abb), (char*)nome);
    if (id == -1) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Erro: Local '%s' não encontrado.", nome);
        msg_erro(buffer);
        return;
    }
    int resultado_grafo = grafo_remover_vertice(s->grafo, id);
    int resultado_abb = abb_remover(s->abb, (char*)nome);
    if(resultado_grafo && resultado_abb) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Local '%s' removido com sucesso.", nome);
        msg_sucesso(buffer);
    } else {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Falha ao remover local '%s'. Verifique se o local existe.", nome);
        msg_erro(buffer);
    }
}

// Remoção de local (vértice) por ID
void sistema_remover_local_por_id(SistemaLocais* s, int id) {
    if (!s || id < 0) {
        msg_erro("Erro: Sistema ou ID inválido.");
        return;
    }
    int resultado_grafo = grafo_remover_vertice(s->grafo, id);
    int resultado_abb = abb_remover(s->abb, (char*)abb_buscar_nome_por_id(*(s->abb), id));
    if(resultado_grafo && resultado_abb) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Local com ID '%d' removido com sucesso.", id);
        msg_sucesso(buffer);
    } else {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Falha ao remover local com ID '%d'. Verifique se o local existe.", id);
        msg_erro(buffer);
    }
}

// Buscar ID por nome
int sistema_buscar_id(SistemaLocais* s,  char* nome) {
    if (!s || !nome) {
        return -1;
    }

    string_maiuscula(nome);

    int id = abb_buscar_id_por_nome(*(s->abb), (char*)nome);

    return id;
}

// Buscar nome por ID
char* sistema_buscar_nome(SistemaLocais* s, int id) {
    if (!s) {
        return NULL;
    }
    char* nome = abb_buscar_nome_por_id(*(s->abb), id);
    if (!nome) {
        return NULL;
    } else {
        return nome;
    }
}

// Impressão dos locais cadastrados
void sistema_imprimir_locais(SistemaLocais* s) {
    if (!s){
        msg_erro("Erro: Sistema inválido.");
        return;
    }
    printf("\n========================================\n");
    printf("     LOCAIS CADASTRADOS (Alfabetico)    \n");
    printf("========================================\n\n");
    abb_percurso_em_ordem(s->abb);
    printf("\n========================================\n");
}

// Cálculo do menor caminho entre dois locais dijkstra
void sistema_calcular_menor_caminho(SistemaLocais* s,  char* nome1,  char* nome2) {
    if (!s || !nome1 || !nome2){
        msg_erro("Erro: Sistema ou nomes dos locais são inválidos.");
        return;
    }
    if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        msg_erro("Grafo vazio ou inexistente. Não é possível calcular o menor caminho.");
        return;
    }

    string_maiuscula(nome1);
    string_maiuscula(nome2);

    int id1 = abb_buscar_id_por_nome(*(s->abb), (char*)nome1);
    int id2 = abb_buscar_id_por_nome(*(s->abb), (char*)nome2);
    if (id1 == -1 || id2 == -1){
        msg_erro("Erro: Um ou ambos os locais não foram encontrados.");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_dijkstra(s->grafo, id1, id2, mapa, tam);
    free(mapa);

    if(!resultado) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "  Nao foi possivel encontrar rota de %s para %s.", nome1, nome2);
        msg_erro(buffer);
    }
}

// Cálculo do menor caminho por ID
void sistema_calcular_menor_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0) {
        msg_erro("Erro: Sistema ou IDs inválidos.");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_dijkstra(s->grafo, id1, id2, mapa, tam);
    free(mapa);

    if(!resultado) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "  Nao foi possivel encontrar rota entre os IDs %d e %d.", id1, id2);
        msg_erro(buffer);
    }
}

// Cálculo da AGM do grafo
void sistema_calcular_agm(SistemaLocais* s) {
    if (!s) {
        msg_erro("Erro: Sistema inválido.");
        return;
    }
     if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        msg_erro("Grafo vazio ou inexistente. Não é possível calcular a AGM.");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_prim(s->grafo, mapa, tam);
    free(mapa);

    if (!resultado) {
        msg_erro("Erro ao calcular a AGM.");
        return;
    }
}

// Impressão do mapa (grafo)
void sistema_imprimir_mapa(SistemaLocais* s) {
    if (!s) {
        msg_erro("Erro: Sistema inválido.");
        return;
    }
    if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        msg_erro("Grafo vazio ou inexistente. Não há adjacências para exibir.");
        return;
    }
    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    grafo_imprimir_adjacencias(s->grafo, mapa, tam);
    free(mapa);
}

// Liberação do sistema
void sistema_liberar(SistemaLocais* s) {
    if (!s){
        msg_erro("Erro: Sistema já liberado.");
        return;
    }
    abb_liberar(s->abb);
    grafo_liberar(s->grafo);
    free(s);
}

// Função para ler o arquivo dados.txt
void ler_arquivo(SistemaLocais* sistema, const char* nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "Erro: Nao foi possivel abrir %s. Verifique se o arquivo esta na pasta correta.", nome_arquivo);
        msg_erro(buffer);
        return;
    }

    int n_locais, n_arestas;
    int id, v1, v2;
    float peso;
    char nome[100];

    // 1. Lendo a quantidade de locais e inserindo no sistema
    if (fscanf(arq, "%d", &n_locais) == 1) {
        for (int i = 0; i < n_locais; i++) {
            fscanf(arq, "%d %s", &id, nome);
            sistema_inserir_local(sistema, nome);
        }
    }

    // 2. Lendo a quantidade de arestas (ruas) e inserindo no sistema
    if (fscanf(arq, "%d", &n_arestas) == 1) {
        for (int i = 0; i < n_arestas; i++) {
            fscanf(arq, "%d %d %f", &v1, &v2, &peso);
            char* nome1 = sistema_buscar_nome(sistema, v1);
            char* nome2 = sistema_buscar_nome(sistema, v2);
            if (nome1 && nome2)
                sistema_inserir_caminho(sistema, nome1, nome2, peso);
        }
    }

    fclose(arq);
    msg_sucesso("Dados carregados com sucesso!");
}
