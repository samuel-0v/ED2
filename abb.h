#define ABB_H

typedef struct abb ABB;

ABB* abb_criar();
void abb_inserir(ABB** raiz, char* nome, int id);
int abb_buscar(ABB* raiz, char* nome);
void abb_percurso_em_ordem(ABB* raiz);
void abb_liberar(ABB* raiz);
int abb_buscar_id(ABB* raiz, char* nome);
char* abb_buscar_nome_por_id(ABB* raiz, int id);