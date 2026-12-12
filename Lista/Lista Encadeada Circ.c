#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA STRUCT

typedef struct lista{
    int info;
    struc lista* prox;
}TLista;

typedef TLista *PLista;

//1 - Busca

PLista busca_circ (PLista ult, int v){
    if(ult == NULL) return ult;
    PLista p;
    for(p = ult->prox; p->info != v && p != ult; p = p->prox);
    if(p->info == v) return p;
    return NULL;
}

//2 - Remoção

PLista remove_circ (PLista ult, int v){
    if(ult == NULL) return ult;
    PLista p = ult->prox;
    PLista ant = ult;

    if(p->info != v){ //Se não está no primeiro, seguir até achar
        do{
            ant = p;
            p = p->prox;
        } while(p->info != v && p != ult->prox);
    }

    if(p->info == v){ //Achei
        if(p == ant) ult == NULL; //único nó
        else 
            ant->prox = p->prox;
        if(p == ult) ult = ant; //Para retornar o removido
        free(p);
    }
    return ult;
}

//3 - Inserção

PLista insere_circ (PLista ult, int v){
    PLista novo;
    novo = (PLista) malloc(sizeof(TLista));
    novo->info = v;
    
    if(ult == NULL){ //Lista vazia
        novo->prox = novo;
        return novo;
    }
    else{
        novo->prox = ult->prox;
        ult->prox = novo;
    }
    return novo; //Inseri no final (retornei novo como o fim da lista)
    /*Ou*/
    return ult; //Inseri no início (retornei o ult como o fim da lista)
}

PLista insere_apos_circ (PLista ult, int x, int v){
    PLista p = busca_circ (ult, x);
    if(p == NULL) return NULL;

    PLista novo = malloc(sizeof(TLista));
    if(novo == NULL) return ult; //Erro de alocação
    novo->info = v;

    novo->prox = p->prox;
    p->prox = novo;
    if(p == ult) return novo;
    return ult;
}

//4 - Impressão

void imprime_circ (PLista ult){
    PLista p = ult;
    if(ult == NULL) return ult;
    do{
        printf("%d\n", p->info);
        p = p->prox;
    } while(p != ult);
}

//5 - Liberação

void libera_cir (PLista ult){
    if(ult == NULL) return;
    PLista p, q; p = ult->prox;
    while(p != ult){
        /*Outra versão:*/
        q = p;  // p = p->prox
        p = p->prox // free (ult->prox)
        free(q); // ult->prox = p
    }
    free(p);
}