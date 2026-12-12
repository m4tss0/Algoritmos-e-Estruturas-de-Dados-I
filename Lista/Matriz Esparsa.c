
#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA STRUCT
#define MAX_LINHA 100

typedef struct no *pme;
struct no {
    int col, val;
    pme prox;
};
typedef pme matriz[MAX_LINHA];


//1 - Inicialização

void inicializa (matriz m, int lin){
    for(int i = 0; i < lin; i++)
        m[i] = NULL;
}
//Matriz é um vetor, então chega como ponteiro 
//Função altera o vetor da main diretamente (sem precisar de **)

//2 - Inserção

void insere (matriz m, int lin, int col, int val){
    pme novo = malloc(sizeof(struct no));
    if(novo == NULL) return;
    novo->col = col;
    novo->val = val;
    novo->prox = NULL;

    if(m[lin] == NULL){
        m[lin] = novo;
    }
    else{
        pme p = m[lin];
        while(p->prox != NULL){
            p = p->prox;
        }
        p->prox = novo;
    }
}

//3 - Impressão

void imprime (matriz m, int lin, int col){
    for(int i = 0; i < lin; i++){
        pme p = m[i];
        for(int j = 0; j < col; j++){
            if(p != NULL && p->col == j){
                printf("%d ", p->val);
                p = p->prox;
            }
            else{
                printf("0 ");
            }
        }
        printf("\n");
    }
}

//4 - Liberação

void libera (matriz m, int lin){
    for(int i = 0; i < lin; i++){
        pme prox;
        pme p = m[i];
        while(p != NULL){
            prox = p->prox;
            free(p);
            p = prox;
        }
        m[i] = NULL;
    }
}

int main(){
    matriz m;
    int i, j, col, lin, val;

    do{
        printf("Qtd de linhas (ate %d): " MAX_LINHA + 1);
        scanf("%d", &lin);
    } while(lin <= 0 || lin > MAX_LINHA );

    printf("Qtd de colunas:");
    scanf("%d", &col);
    inicializa(m, lin);

    for(i = 0; i < lin; i++){
        for(j = 0; j < col; j++){
            printf("m[%d][%d]: ", i, j);
            scanf("%d", &val);
            if(val != 0) insere(m, lin, col, val);
        }
    }
    imprime(m, lin, col);
    libera(m, lin);
    return 0;
}