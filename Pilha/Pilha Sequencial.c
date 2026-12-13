#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA PILHA SEQUENCIAL

#define MAX_PILHA 6
typedef struct{
    int vet[MAX_PILHA];
    int topo;
}TPilha;

/* Regra do Topo:
Pilha vazia -- Valor topo = -1
1 Elemento -- Valor topo = 0
n Elementos -- Valor topo = n-1
Pilha cheia -- Valor topo = MAX_PILHA -1
*/

// 1. Criar

TPilha* nova (){
    TPilha *np = (TPilha *) malloc(sizeof(TPilha));
    if(np == NULL) return NULL;
    np->topo = -1;
    return np;
}

// 2. PUSH (Empilhar)

int Push (TPilha *p, int val){
    if(p->topo >= MAX_PILHA - 1) //Verificar evita estouro (Overflow)
        return -1;
    p->topo++;
    p->vet[p->topo] = val; 
    return 0;
}

// 3. POP (Desempilhar) 

int Pop(TPilha *p, int *val){ //Valor como ponteiro para sair o original alterado
    if(p->topo < 0) return -1;  //Verificar evita o Underflow
    *val = p->vet[p->topo]; //lê o topo
    p->topo--; //Só move a posição do topo, não apaga
    return 0;
}

// 4. Peek (Consultar topo)

int peek(TPilha *p, int *val){
    if(p->topo < 0) return -1;
    *val = p->vet[p->topo];
    return 0;
}

// 5. Listar elementos

void listar(TPilha *p){
    if(p->topo < 0) { printf("Pilha vazia.\n"); return; }
        for(int i = p->topo; i >= 0; i--){
            printf(" %d\n", p->vet[i]);
    }   
}

// 6. Liberação

TPilha* libera(TPilha *p){
    free(p);
    return NULL; // Na main "p = libera(p)"
}

/* Devolve 1 se a pilha esta vazia e 0 caso contrario */
int vazia(TPilha* p) {
    return p->topo < 0;
}

/* Devolve 1 se a pilha esta cheia e 0 caso contrario */
int cheia(TPilha* p) {
    return p->topo >= MAX_PILHA - 1;
}