#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sistema_locais.h"

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    SistemaLocais* sistema = sistema_criar();
    int opcao;
    char nome_origem[100], nome_destino[100];
    float peso;

    do {
        printf("\n========================================\n");
        printf("   SISTEMA DE ROTAS URBANAS - UBERLANDIA\n");
        printf("========================================\n");
        printf("  1. Carregar Dados (dados.txt)\n");
        printf("  2. Listar Locais (Ordem Alfabetica)\n");
        printf("  3. Visualizar Mapa de Rotas Diretas\n");
        printf("  4. CALCULAR MENOR CAMINHO (Dijkstra)\n");
        printf("  5. GERAR ARVORE GERADORA MINIMA (Prim)\n");
        printf("\n  -- Gerenciamento de Locais --\n");
        printf("  6. Adicionar Novo Local\n");
        printf("  7. Remover Local\n");
        printf("  8. Buscar local pelo nome\n");
        printf("\n  -- Gerenciamento de Conexoes --\n");
        printf("  9. Inserir Novo Caminho/Rua\n");
        printf("  10. Remover Caminho/Rua\n");
        printf("\n  0. Sair do Programa\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            continue;
        }

        switch (opcao) {
            case 1:
                printf("\nLendo arquivo de dados...\n");
                ler_arquivo(sistema, "dados.txt");
                break;

            case 2:
                printf("\n--- Locais Cadastrados (ABB) ---\n");
                sistema_imprimir_locais(sistema);
                break;

            case 3:
                printf("\n--- Mapa de Adjacencias (Grafo) ---\n");
                sistema_imprimir_mapa(sistema);
                break;

            case 4:
                printf("\n--- Calcular Menor Caminho ---\n");
                printf("Digite o local de PARTIDA: ");
                scanf("%s", nome_origem);
                printf("Digite o local de DESTINO: ");
                scanf("%s", nome_destino);
                // Chama a lógica que integra ABB (busca ID) e Grafo (Dijkstra)
                sistema_calcular_menor_caminho(sistema, nome_origem, nome_destino);
                break;

            case 5:
                printf("\n--- Gerando Arvore Geradora Minima (AGM) ---\n");
                // Mostra a malha rodoviária mais eficiente que conecta todos os pontos
                sistema_calcular_agm(sistema);
                break;

            case 6:
                printf("\nNome do local a inserir: ");
                scanf("%s", nome_origem);
                sistema_inserir_local(sistema, nome_origem);
                break;

            case 7:
                printf("\nNome do local a remover: ");
                scanf("%s", nome_origem);
                sistema_remover_local(sistema, nome_origem);
                break;

            case 8:
                printf("\nDigite o nome para buscar o ID: ");
                scanf("%s", nome_origem);
                int id = sistema_buscar_id(sistema, nome_origem);
                if (id != -1) printf("O ID de '%s' e: %d\n", nome_origem, id);
                else printf("Local nao encontrado.\n");
                break;

            case 9:
                printf("\nOrigem da nova rua: "); scanf("%s", nome_origem);
                printf("Destino da nova rua: "); scanf("%s", nome_destino);
                printf("Distancia (Peso): "); scanf("%f", &peso);
                sistema_inserir_caminho(sistema, nome_origem, nome_destino, peso);
                break;

            case 10:
                printf("\nOrigem da rua a remover: "); scanf("%s", nome_origem);
                printf("Destino da rua a remover: "); scanf("%s", nome_destino);
                sistema_remover_caminho(sistema, nome_origem, nome_destino);
                break;

            case 0:
                printf("\nFinalizando o sistema...\n");
                sistema_liberar(sistema);
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}