#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA STRUCT

typedef struct lista2{
    int info;
    struct lista2* prox;
    struct lista2* ant;
}TLista2;
typedef TLista2 *PLista2;

//1 - Busca (SERVE PARA A SIMPLES ENCADEADA)

PLista2 busca_2 (PLista2 l, int v){ //Recursiva
    if(l == NULL) return l;
    if(l->info == v) return l;
    return busca(l->prox, v);
}
PLista2 busca_2 (PLista2 l, int v){ //Iterativa
    if(l == NULL) return l;
    if(l->info == v) return l;
    for(p = l; p->prox != NULL; p = p->prox);
    if(p->info == v) return p;
    return NULL;
}

//2 - Remoção 

PLista2 remove_2 (PLista2 l, int v){
    PLista2 p;
    p = busca_2(l, v); //Já abrange o caso de l == NULL
    if(p == NULL) return l;
    if(p != l)
        p->ant->prox = p->prox;
    else //Ou seja p = l
        l = l->prox;
    if(p->prox != NULL)
        p->prox->ant = p->ant; //Abrange o caso de p = l
    free(p);
    return l;
}

//3 - Inserção

PLista2 insere_inicio (PLista2 l, int v){
    PLista2 novo;
    novo = (PLista2) malloc(sizeof(TLista2));
    novo->info = v;
    novo->ant = NULL; //Ou l->ant (que já é NULL)
    novo->prox =l;
    l->ant = novo;
    return novo;
}

PLista2 insere_meiofim (PLista2 l, int v){
    PLista2 p;
    PLista2 novo = (PLista2) malloc(sizeof(TLista2));
    novo->info = v;
    if(l == NULL){
        novo->ant = novo->prox = NULL;
        return novo;
    }
    for(p = l; p->prox != NULL && p->info < v; p = p->prox);
    if(p->info < v){ //Inserir novo após p
        novo->prox = p->prox; //NULL se for o último
        novo->ant = p;
        p->prox = novo;
    }
    else{ //Inserir novo antes de p (Sem ser o início)
        novo->ant = p->ant;
        novo->prox = p;
        p->ant = novo;
        if(p != l) p->ant->prox = novo;
        else l = novo;
    }
    return (l);
}


//4 - Impressão (IGUAL DA SIMPLES ENCADEADA)

void lista_imprime2 (PLista2 l) {
    if (l == NULL) {
        printf("Lista vazia\n");
        return;
    }
    for (PLista2 p = l; p != NULL; p = p->prox)
        printf("info: %d\n", p->info);
}

//5 - Liberação (IGUAL DA SIMPLES ENCADEADA)

void lista_libera (PLista2 l){
    if(l == NULL) return;
    PLista2 p = l;
    while(p != NULL){
        l = p->prox;
        free(p);
        p = l;
    }
    return NULL; //Para evitar que l aponte para memória liberada
    //Na main, chamar l = lista_libera(l) para atribuir OU usar void lista_libera(PLista *l)
}