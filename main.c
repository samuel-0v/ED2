#include <stdio.h>
#include <string.h>
#include "sistema_locais.h"

// Função para exibir o menu principal
void exibir_menu() {
    printf("\n--- SISTEMA DE ROTAS URBANAS (Uberlândia) ---\n");
    printf("1. Ler arquivo de entrada\n");
    printf("2. Buscar local pelo nome\n");
    printf("3. Listar todos os locais (Ordem Alfabetica)\n");
    printf("4. Buscar menor rota entre dois locais\n");
    printf("5. Exibir todas as rotas diretas (Grafo)\n");
    printf("6. Rota de menor custo (Arvore Geradora Minima)\n");
    printf("7. Encerrar o programa\n");
    printf("Escolha: ");
}


// Função para ler o arquivo dados.txt
void ler_arquivo(SistemaLocais* sistema) {
    FILE *arq = fopen("dados.txt", "r");
    if (arq == NULL) {
        printf("Erro: Nao foi possivel abrir dados.txt. Verifique se o arquivo esta na pasta correta.\n");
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
                sistema_inserir_aresta(sistema, nome1, nome2, peso);
        }
    }

    fclose(arq);
    printf("Dados carregados com sucesso!\n");
}

int main() {
    SistemaLocais* sistema = sistema_criar();
    int opcao;

    do {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) break;

        switch (opcao) {
            case 1:
                //1. Ler arquivo de entrada
                printf("Lendo arquivo de entrada...\n");
                ler_arquivo(sistema);
                break;
            case 2:
                //2. Buscar local pelo nome
                printf("Digite o nome do local: ");
                char busca_nome[100];
                scanf("%s", busca_nome);
                int id_encontrado = sistema_buscar_id(sistema, busca_nome);
                if (id_encontrado != -1)
                    printf("Local encontrado! ID correspondente: %d\n", id_encontrado);
                else
                    printf("Aviso: Local '%s' nao encontrado.\n", busca_nome);
                break;

            case 3:
                //3. Listar todos os locais (Ordem Alfabetica)
                printf("\n--- Lista de Locais (Ordem Alfabetica) ---\n");
                sistema_imprimir_locais(sistema);
                break;

            case 4:
                //4. Buscar menor rota entre dois locais
                printf("Digite o local de ORIGEM: ");
                char nome_origem[100];
                scanf("%s", nome_origem);
                int id_origem = sistema_buscar_id(sistema, nome_origem);

                printf("Digite o local de DESTINO: ");
                char nome_destino[100];
                scanf("%s", nome_destino);
                int id_destino = sistema_buscar_id(sistema, nome_destino);

                if (id_origem != -1 && id_destino != -1) {
                    printf("\nCalculando a menor rota de %s para %s...\n", nome_origem, nome_destino);
                    sistema_calcular_menor_caminho(sistema, nome_origem, nome_destino);
                }
                break;

            case 5:
                //5. Exibir todas as rotas diretas (Grafo)
                printf("\n--- Rotas Diretas (Grafo) ---\n");
                sistema_imprimir_grafo(sistema);
                break;

            case 6:
                //6. Rota de menor custo (Arvore Geradora Minima)
                printf("\nCalculando a rede de menor custo para conectar todos os locais...\n");
                sistema_calcular_agm(sistema);
                break;

            case 7:
                //7. Encerrar o programa
                printf("Encerrando o programa...\n");
                sistema_liberar(sistema);
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 7);

    return 0;
}
