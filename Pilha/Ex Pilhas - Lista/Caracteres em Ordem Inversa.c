/* Escreva um programa que leia uma sequência de caracteres e os imprima em ordem inversa.
Use uma pilha como estrutura de dados*/

#include <stdio.h>
#include <stdlib.h>

typedef struct pilha{
    char info;
    struct pilha *prox;
}TPilha;
typedef TPilha *PPilha;

PPilha Push(PPilha pilha, char i){ //Não precisa ser ponteiro (por referência), passo como v
    PPilha novo = (PPilha) malloc(sizeof(TPilha));
    if(novo == NULL) return pilha;
    novo->info = i;
    novo->prox = pilha; //liga no antigo topo
    return novo; //novo nó é o topo agora
}

PPilha Pop(PPilha pilha, char *v){ //Irá alterar o valor de v, então precisa ser ponteiro(por referência), passo como &v
    PPilha p = pilha;
    if(pilha == NULL) return pilha;
    *v = p->info;
    pilha = p->prox; 
    free(p); // Ponteiro auxiliar para destruir nó
    return pilha;
}

int main(){
    PPilha inverter = NULL;
    char c; int ch;
    printf("Digite uma sequencia de caracteres: ");
    while((ch = getchar()) != '\n' && ch != EOF){
        inverter = Push(inverter, (char) ch);
    }
    printf("Sequencia invertida: ");
    while(inverter != NULL){
        inverter = Pop(inverter, &c);
        printf("%c", c);
    }
    printf("\n");
    return 0;
}