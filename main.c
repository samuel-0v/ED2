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
            case 0:
                printf("\n  Encerrando o programa. Ate logo!\n");
                sistema_liberar(sistema);
                break;
            case 1:
                printf("\n  Carregando dados do arquivo...\n");
                ler_arquivo(sistema, "dados.txt");
                break;

            case 2: {
                printf("\n  Digite o nome do local: ");
                char busca_nome[100];
                scanf("%s", busca_nome);
                int id = sistema_buscar_id(sistema, busca_nome);
                if (id == -1) {
                    printf("  Local '%s' nao encontrado.\n", busca_nome);
                } else {
                    printf("\n  %-20s  ID: %d\n", busca_nome, id);
                }
                break;
            }

            case 3:
                sistema_imprimir_locais(sistema);
                break;

            case 4: {
                printf("\n  Digite o local de ORIGEM:  ");
                char nome_origem[100];
                scanf("%s", nome_origem);

                printf("  Digite o local de DESTINO: ");
                char nome_destino[100];
                scanf("%s", nome_destino);

                sistema_calcular_menor_caminho(sistema, nome_origem, nome_destino);
                break;
            }

            case 5:
                sistema_imprimir_mapa(sistema);
                break;

            case 6:
                sistema_calcular_agm(sistema);
                break;
            case 7:
                menu_expandido(sistema);
                break;

            default:
                printf("\n  Opcao invalida! Escolha entre 0 e 7.\n");
        }
    } while (opcao != 0);

    return 0;
}
