#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
        printf("Erro: Sistema ou IDs inválidos.\n");
        return;
    }
    int resultado = grafo_inserir_aresta(s->grafo, id1, id2, peso);
    if (resultado) {
        printf("Caminho entre %s e %s inserido com sucesso.\n", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
    } else {
        printf("Erro: Falha ao inserir caminho entre %s e %s.\n", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
    }
}

// Remoção de caminho (aresta)
void sistema_remover_caminho(SistemaLocais* s,  char* nome1,  char* nome2) {
    if (!s || !nome1 || !nome2){
        printf("Erro: Sistema ou nomes dos locais são inválidos.\n");
        return;
    }
    int id1 = abb_buscar_id_por_nome(*(s->abb), (char*)nome1);
    int id2 = abb_buscar_id_por_nome(*(s->abb), (char*)nome2);
    if (id1 == -1 || id2 == -1) {
        printf("Erro: Um ou ambos os locais não foram encontrados.\n");
        return;
    }
    int resultado = grafo_remover_aresta(s->grafo, id1, id2);
    if(resultado) {
        printf("Caminho entre %s e %s removido com sucesso.\n", nome1, nome2);
    } else {
        printf("Falha ao remover caminho entre %s e %s. Verifique se os IDs existem e se o caminho existe.\n", nome1, nome2);
    }
}

// Remoção de caminho (aresta) por ID
void sistema_remover_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0){
        printf("Erro: Sistema ou IDs inválidos.\n");
        return;
    }
    int resultado = grafo_remover_aresta(s->grafo, id1, id2);
    if(resultado) {
        printf("Caminho entre %s e %s removido com sucesso.\n", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
    } else {
        printf("Falha ao remover caminho entre %s e %s. Verifique se os IDs existem e se o caminho existe.\n", abb_buscar_nome_por_id(*(s->abb), id1), abb_buscar_nome_por_id(*(s->abb), id2));
    }
}

// Remoção de local (vértice) por nome
void sistema_remover_local(SistemaLocais* s,  char* nome) {
    if (!s || !nome){
        printf("Erro: Sistema ou nome do local é inválido.\n");
        return;
    }
    int id = abb_buscar_id_por_nome(*(s->abb), (char*)nome);
    if (id == -1) {
        printf("Erro: Local '%s' não encontrado.\n", nome);
        return;
    }
    int resultado_grafo = grafo_remover_vertice(s->grafo, id);
    int resultado_abb = abb_remover(s->abb, (char*)nome);
    if(resultado_grafo && resultado_abb) {
        printf("Local '%s' removido com sucesso.\n", nome);
    } else {
        printf("Falha ao remover local '%s'. Verifique se o local existe.\n", nome);
    }
}

// Remoção de local (vértice) por ID
void sistema_remover_local_por_id(SistemaLocais* s, int id) {
    if (!s || id < 0) {
        printf("Erro: Sistema ou ID inválido.\n");
        return;
    }
    int resultado_grafo = grafo_remover_vertice(s->grafo, id);
    int resultado_abb = abb_remover(s->abb, (char*)abb_buscar_nome_por_id(*(s->abb), id));
    if(resultado_grafo && resultado_abb) {
        printf("Local com '%s' removido com sucesso.\n", abb_buscar_nome_por_id(*(s->abb), id));
    } else {
        printf("Falha ao remover local com ID '%d'. Verifique se o local existe.\n", id);
    }
}

// Buscar ID por nome
int sistema_buscar_id(SistemaLocais* s,  char* nome) {
    if (!s || !nome) {
        return -1;
    }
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
        printf("Erro: Sistema inválido.\n");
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
        printf("Erro: Sistema ou nomes dos locais são inválidos.\n");
        return;
    }
    if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        printf("Grafo vazio ou inexistente. Não é possível calcular o menor caminho.\n");
        return;
    }
    int id1 = abb_buscar_id_por_nome(*(s->abb), (char*)nome1);
    int id2 = abb_buscar_id_por_nome(*(s->abb), (char*)nome2);
    if (id1 == -1 || id2 == -1){
        printf("Erro: Um ou ambos os locais não foram encontrados.\n");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_dijkstra(s->grafo, id1, id2, mapa, tam);
    free(mapa);

    if(!resultado) {
        printf("  Nao foi possivel encontrar rota de %s para %s.\n", nome1, nome2);
    }
}

// Cálculo do menor caminho por ID
void sistema_calcular_menor_caminho_por_id(SistemaLocais* s, int id1, int id2) {
    if (!s || id1 < 0 || id2 < 0) {
        printf("Erro: Sistema ou IDs inválidos.\n");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_dijkstra(s->grafo, id1, id2, mapa, tam);
    free(mapa);

    if(!resultado) {
        printf("  Nao foi possivel encontrar rota entre os IDs %d e %d.\n", id1, id2);
    }
}

// Cálculo da AGM do grafo
void sistema_calcular_agm(SistemaLocais* s) {
    if (!s) {
        printf("Erro: Sistema inválido.\n");
        return;
    }
     if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        printf("Grafo vazio ou inexistente. Não é possível calcular a AGM.\n");
        return;
    }

    int tam;
    char** mapa = construir_mapa_nomes(s, &tam);
    int resultado = grafo_prim(s->grafo, mapa, tam);
    free(mapa);

    if (!resultado) {
        printf("  Erro ao calcular a AGM.\n");
        return;
    }
}

// Impressão do mapa (grafo)
void sistema_imprimir_mapa(SistemaLocais* s) {
    if (!s) {
        printf("Erro: Sistema inválido.\n");
        return;
    }
    if (!s->grafo || grafo_num_vertices(s->grafo) == 0) {
        printf("Grafo vazio ou inexistente. Não há adjacências para exibir.\n");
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
        printf("Erro: Sistema já liberado.\n");
        return;
    }
    abb_liberar(s->abb);
    grafo_liberar(s->grafo);
    free(s);
}

// Função para exibir o menu principal
void exibir_menu() {
    printf("\n========================================\n");
    printf("   SISTEMA DE ROTAS URBANAS (Uberlandia)\n");
    printf("========================================\n");
    printf("  [1] Ler arquivo de entrada\n");
    printf("  [2] Buscar local pelo nome\n");
    printf("  [3] Listar todos os locais\n");
    printf("  [4] Buscar menor rota entre dois locais\n");
    printf("  [5] Exibir todas as rotas diretas\n");
    printf("  [6] Arvore Geradora Minima (AGM)\n");
    printf("  [7] Expandir menu\n");
    printf("  [0] Encerrar o programa\n");
    printf("========================================\n");
    printf("  Escolha uma opcao: ");
}

// Função para exibir o menu expandido
void exibir_menu_expandido() {
    printf("\n+--------------------------------------+\n");
    printf("|          MENU EXPANDIDO              |\n");
    printf("+--------------------------------------+\n");
    printf("  [1]  Inserir local\n");
    printf("  [2]  Remover local (por nome)\n");
    printf("  [3]  Remover local (por ID)\n");
    printf("  [4]  Inserir caminho (por nome)\n");
    printf("  [5]  Inserir caminho (por ID)\n");
    printf("  [6]  Remover caminho (por nome)\n");
    printf("  [7]  Remover caminho (por ID)\n");
    printf("  [8]  Buscar ID por nome\n");
    printf("  [9]  Buscar nome por ID\n");
    printf("  [10] Menor caminho por ID\n");
    printf("  [11] Exibir todas as rotas diretas\n");
    printf("  [12] Arvore Geradora Minima (AGM)\n");
    printf("  [0]  Voltar ao menu principal\n");
    printf("+--------------------------------------+\n");
    printf("  Escolha uma opcao: ");
}

// Loop do menu expandido
int menu_expandido(SistemaLocais* s) {
    int sub;
    do {
        exibir_menu_expandido();
        if (scanf("%d", &sub) != 1) {
            while (getchar() != '\n');
            printf("\n  Entrada invalida.\n");
            continue;
        }

        switch (sub) {
            case 1: {
                printf("\n  Nome do local: ");
                char nome[100];
                scanf("%s", nome);
                sistema_inserir_local(s, nome);
                break;
            }
            case 2: {
                printf("\n  Nome do local a remover: ");
                char nome[100];
                scanf("%s", nome);
                sistema_remover_local(s, nome);
                break;
            }
            case 3: {
                printf("\n  ID do local a remover: ");
                int id;
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                sistema_remover_local_por_id(s, id);
                break;
            }
            case 4: {
                printf("\n  Nome do local de ORIGEM:  ");
                char n1[100];
                scanf("%s", n1);
                printf("  Nome do local de DESTINO: ");
                char n2[100];
                scanf("%s", n2);
                printf("  Peso (distancia): ");
                float peso;
                if (scanf("%f", &peso) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                sistema_inserir_caminho(s, n1, n2, peso);
                break;
            }
            case 5: {
                printf("\n  ID de ORIGEM:  ");
                int id1, id2;
                if (scanf("%d", &id1) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                printf("  ID de DESTINO: ");
                if (scanf("%d", &id2) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                printf("  Peso (distancia): ");
                float peso;
                if (scanf("%f", &peso) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                sistema_inserir_caminho_por_id(s, id1, id2, peso);
                break;
            }
            case 6: {
                printf("\n  Nome do local de ORIGEM:  ");
                char n1[100];
                scanf("%s", n1);
                printf("  Nome do local de DESTINO: ");
                char n2[100];
                scanf("%s", n2);
                sistema_remover_caminho(s, n1, n2);
                break;
            }
            case 7: {
                printf("\n  ID de ORIGEM:  ");
                int id1, id2;
                if (scanf("%d", &id1) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                printf("  ID de DESTINO: ");
                if (scanf("%d", &id2) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                sistema_remover_caminho_por_id(s, id1, id2);
                break;
            }
            case 8: {
                printf("\n  Nome do local: ");
                char nome[100];
                scanf("%s", nome);
                int id = sistema_buscar_id(s, nome);
                if (id == -1)
                    printf("  Local '%s' nao encontrado.\n", nome);
                else
                    printf("  %-20s  ID: %d\n", nome, id);
                break;
            }
            case 9: {
                printf("\n  ID do local: ");
                int id;
                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                char* nome = sistema_buscar_nome(s, id);
                if (!nome)
                    printf("  Local com ID %d nao encontrado.\n", id);
                else
                    printf("  ID %-5d  Nome: %s\n", id, nome);
                break;
            }
            case 10: {
                printf("\n  ID de ORIGEM:  ");
                int id1, id2;
                if (scanf("%d", &id1) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                printf("  ID de DESTINO: ");
                if (scanf("%d", &id2) != 1) {
                    while (getchar() != '\n');
                    printf("  Entrada invalida.\n");
                    break;
                }
                sistema_calcular_menor_caminho_por_id(s, id1, id2);
                break;
            }
            case 11:
                sistema_imprimir_mapa(s);
                break;

            case 12:
                sistema_calcular_agm(s);
                break;
            case 0:
                printf("\n  Voltando ao menu principal...\n");
                break;
            default:
                printf("\n  Opcao invalida! Escolha entre 0 e 10.\n");
        }
    } while (sub != 0);

    return 0;
}


// Função para ler o arquivo dados.txt
void ler_arquivo(SistemaLocais* sistema, const char* nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        printf("Erro: Nao foi possivel abrir %s. Verifique se o arquivo esta na pasta correta.\n", nome_arquivo);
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
    printf("Dados carregados com sucesso!\n");
}
