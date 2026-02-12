typedef struct no* ABB;

ABB* abb_criar();

int abb_inserir(ABB* raiz, char* nome, int id);
int abb_remover(ABB* raiz, const char* nome);

int abb_total_no(ABB* raiz);

char* abb_buscar_nome_por_id(ABB raiz, int id);
int abb_buscar_id_por_nome(ABB raiz, char* nome);

void abb_percurso_em_ordem(ABB* raiz);

void abb_liberar(ABB* raiz);