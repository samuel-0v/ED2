#include <stdio.h>
#include <string.h>
#include "sistema_locais.h"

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
                ler_arquivo(sistema, "dados.txt");
                break;
            case 2:
                //2. Buscar local pelo nome
                printf("Digite o nome do local: ");
                char busca_nome[100];
                scanf("%s", busca_nome);
                sistema_buscar_id(sistema, busca_nome);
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

                printf("Digite o local de DESTINO: ");
                char nome_destino[100];
                scanf("%s", nome_destino);

                sistema_calcular_menor_caminho(sistema, nome_origem, nome_destino);
                break;

            case 5:
                //5. Exibir todas as rotas diretas (Grafo)
                printf("\n--- Rotas Diretas (Grafo) ---\n");
                sistema_imprimir_mapa(sistema);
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
