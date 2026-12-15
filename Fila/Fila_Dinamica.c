#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DOS NÓS E DA FILA DINÂMICA

typedef struct no{
    int info;
    struct no *prox;
}TNo;
typedef TNo *PNo;

typedef struct fila{
    PNo ini;
    PNo fim;
}TFila;
typedef TFila *PFila;

/*Estrutura do tipo FIFO (First In, First Out)*/
/*ATENÇÃO: FILA NÃO É NULA AO CRIAR, APENAS SE INICIALIZÁ-LAS ASSIM, MAS O NÓ PODE SER*/

// 1. Inicializar

PFila cria(){
    PFila f = (PFila) malloc(sizeof(TFila));
    if(f == NULL) return NULL;
    f->ini = f->fim = NULL;
    return(f);
}

// 2. Inserção

PFila inserir(PFila f, int v){
    PNo novo = (PNo) malloc(sizeof(TNo));
    if(novo == NULL) return f;
    novo->info = v;
    novo->prox = NULL;
    if(f->fim != NULL) f->fim->prox = novo;
    else f->ini = novo;
    f->fim = novo;
    return f;
}

// 3. Remoção

PFila remover(PFila f, int *v){ //Lembrar de não nomear remove(Pois é uma função de <stdio.h>)
    if(f->ini == NULL) return f; //Fila vazia
    else{
        PNo p = f->ini;
        *v = p->info;
        f->ini = p->prox; //Ou f->ini = f->ini->prox;
        if(f->ini == NULL) f->fim = NULL; //Fila ficou vazia
        free(p);
    }
    return f;
}

// 4. Impressão:

void imprime(PFila f){
    PNo p;
    if(f->ini == NULL) printf("Fila vazia.\n");
    else{
        for(p = f->ini; p != NULL; p = p->prox){
            printf("%d ", p->info);
        }
        printf("\n");
    }
}

// 5. Liberação

void libera(PFila f){
    PNo p = f->ini;
    while(p != NULL){ //Poderia ser um for também
        PNo aux = p->prox;
        free(p);
        p = aux;
    }
    free(f);
}

// Complementos: Verificar se está vazia, e peek no primeiro elemento

/* (complemento) 1 se a fila esta vazia */
int vazia(PFila f) {
   return (f->ini == NULL); //0 (False) - fila não vazia & 1 (True) - fila vazia 
}

/* (complemento) le o primeiro sem remover; 1 = ok, 0 = fila vazia */
int primeiro(PFila f, int *v) {
   if (f->ini == NULL) //0 (False) - fila não vazia & 1 (True) - fila vazia
      return 0;
   *v = f->ini->info;
   return 1;
}