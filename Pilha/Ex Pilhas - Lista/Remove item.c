/*Utilizando as operações de manipulação de pilhas vistas em sala, 
uma pilha auxiliar e uma variável do tipo TItem, escreva um procedimento que remove um item com chave c 
de uma posição qualquer de uma pilha. Note que você não tem acesso 
à estrutura interna da pilha (Topo, Item, etc), apenas às operações de manipulação. */


#include <stdio.h>
#include <stdlib.h>

typedef struct pilha{
    int info;
    struct pilha *prox;
}TPilha;
typedef TPilha *PPilha;

int peek(PPilha pilha, int *v){
    if(pilha == NULL) return 1; //Indica erro, retorna 1, pois função retorna int
    *v = pilha->info;
    return 0;
}

PPilha libera(PPilha pilha){
    PPilha ant;
    while(pilha != NULL){
        ant = pilha;
        pilha = pilha->prox;
        free(ant);
    }
    return NULL;
}

PPilha Push(PPilha pilha, int i){
    PPilha novo = (PPilha) malloc(sizeof(TPilha));
    if(novo == NULL) return pilha;
    novo->info = i;
    novo->prox = pilha; //liga no antigo topo
    return novo; //novo nó é o topo agora
}


PPilha Pop(PPilha pilha, int *v){ 
    PPilha p = pilha;
    if(pilha == NULL) return pilha;
    *v = p->info;
    pilha = p->prox; 
    free(p); // Ponteiro auxiliar para destruir nó
    return pilha;
}

void imprime(PPilha pilha){
    for(PPilha q = pilha; q != NULL; q = q->prox)
        printf("%d\n", q->info);
}

PPilha remove_item(PPilha p, int c){
    int encontrou = 0, v;
    PPilha aux = NULL;
    while(peek(p, &v) == 0){
        p = Pop(p, &v);
        if(v == c){
            encontrou = 1;
        }
        else{
            aux = Push(aux, v);
        }
    }
    if(encontrou == 0){
        printf("Elemento não encontrado.\n");
    }
    while(peek(aux, &v) == 0){
        aux = Pop(aux, &v); 
        p = Push(p, v);
    }
    return p;
}

int main(){
    PPilha p = NULL;
    p = Push(p, 2);
    p = Push(p, 5);
    p = Push(p, 3);
    p = Push(p, 5);
    p = Push(p, 8);

    printf("Pilha antes da remocao:\n"); 
    imprime(p);
    printf("\n");

    p = remove_item(p, 5);

    printf("Pilha apos a remocao:\n");
    imprime(p);
    printf("\n");

    p = libera(p);
    return 0;
}