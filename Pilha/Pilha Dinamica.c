#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA PILHA DINÂMICA

typedef struct pilha{
    int info;
    struct pilha *prox;
}TPilha;
typedef TPilha *PPilha;

/* OBS: 1. Representada por único ponteiro/nó
        2. Úlitmo nó (base) -> prox == NULL
        3. Pilha vazia: topo == NULL
        4. Acessa nós a partir do topo */

// 1. Inicializar

PPilha inicializa (void){
    return NULL; //Pilha vazia é o ponteiro NULL
}
int vazia(PPilha pilha){
    return pilha == NULL; // Primeiro compara pilha == NULL (1 se iguais), depois o return devolve esse valor
}

// 2. PUSH (Empilhar)

PPilha Push(PPilha pilha, int i){ //Apenas consulta o topo, não precisa ser ponteiro (por referência), passo como v
    PPilha novo = (PPilha) malloc(sizeof(TPilha));
    if(novo == NULL) return pilha;
    novo->info = i;
    novo->prox = pilha; //liga no antigo topo
    return novo; //novo nó é o topo agora
}

// 3. POP (Desempilhar)

PPilha Pop(PPilha pilha, int *v){ //Irá alterar o valor de v, então precisa ser ponteiro(por referência), passo como &v
    PPilha p = pilha;
    if(pilha == NULL) return pilha;
    *v = p->info;
    pilha = p->prox; 
    free(p); // Ponteiro auxiliar para destruir nó
    return pilha;
}

// 4. Peek (Consultar topo)

int peek(PPilha pilha, int *v){
    if(pilha == NULL) return 1; //Indica erro, retorna 1, pois função retorna int
    *v = pilha->info;
    return 0;
}

// 5. Imprimir

void imprime(PPilha pilha){
    for(PPilha q = pilha; q != NULL; q = q->prox)
        printf("%d\n", q->info);
}

// 6. Liberar

PPilha libera(PPilha pilha){
    PPilha ant;
    while(pilha != NULL){
        ant = pilha;
        pilha = pilha->prox;
        free(ant);
    }
    return NULL;
}

// 7. Busca

PPilha busca(PPilha pilha, int i){
    if(pilha == NULL) return pilha;
    int j;
    PPilha p;
    for(p = pilha; p != NULL && p->info != i; p = p->prox);
    if(p != NULL)
        printf("Elemento na pilha.\n");
    else
        printf("Elemento nao encontrado.\n");
    return p; //Nó encontrado ou NULL se não achou
}

PPilha busca(PPilha pilha, int i){ //Essa versão vai destruindo com o pop
    int j;
    while(pilha != NULL){
        pilha = pop(pilha, &j);      // remove o topo e guarda o valor em j
        if(j == i){
            printf("Elemento na pilha\n");
            return pilha;            // o que sobrou depois de remover o elemento
        }
    }
    printf("Elemento não encontrado\n");
    return NULL;                     // a pilha foi toda removida
}

