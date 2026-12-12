#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA STRUCT

typedef struct lista2{
    int info;
    struct lista2* prox;
    struct lists2* ant;
}TLista2
typedef TLista2 *PLista2;

// 1 - Busca

PLista2 busca_circ2 (PLista2 l, int v){
    PLista2 p = l;
    if(l == NULL) return l;
    if(p->info == v) return p;
    for(p = l->prox; p->info != v && p != l; p = p->prox);
    if(p == l) return NULL;
    return p;
}

// 2 - Remoção

PLista2 remove2_circ (PLista2 l, int v){
    PLista2 p = l;
    p = busca_circ2 (l,v);
    if(p == NULL) return l;
    if(p != l)
        p->ant->prox = p->prox;
    else
        l = 
}

// 3 - Inserção 


// 4 - Impressão 

void imprime_circular_rev (PLista2 l){
    PLista2 p = l;
    if(p != NULL){ //Exclui caso fila vazia
        do{
            printf("%d\n", p->info);
            p = p->ant;
        } while(p != l);
    }
}