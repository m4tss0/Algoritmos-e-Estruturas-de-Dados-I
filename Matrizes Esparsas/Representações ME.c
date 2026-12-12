// Representação 1: Vetor de Triplas / Matriz Condensada (`vetme`)
typedef struct{
    int lin;
    int col;
    int val;
}Tripla;

typedef struct{
    Tripla *elementos;
    int num_linhas;
    int num_colunas;
    int qtd_nao_nulos;
} MatrizTriplas;

//Representação 2: Vetor de Listas Encadeadas por Linha

#define MAX_LINHA 100

typedef struct no *pme;
struct no{
    int col;
    int val;
    pme prox;
};

typedef pme matriz[MAX_LINHA];
