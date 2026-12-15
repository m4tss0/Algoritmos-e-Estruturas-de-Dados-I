/* Faça um programa que converte uma expressão escrita na forma 
infixa totalmente parametrizada para a forma posfixa*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct pilha{
    char info;               
    struct pilha *prox;
}TPilha;
typedef TPilha *PPilha;

int vazia(PPilha p){
    return p == NULL;
}

PPilha Push(PPilha pilha, char i){
    PPilha novo = (PPilha) malloc(sizeof(TPilha));
    if(novo == NULL) return pilha;
    novo->info = i;
    novo->prox = pilha;      
    return novo;             
}

PPilha Pop(PPilha pilha, char *v){
    PPilha p = pilha;
    if(pilha == NULL) return pilha;
    *v = p->info;
    pilha = p->prox;
    free(p);
    return pilha;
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

int prioridade(char op){
    switch(op){
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
        case '(': return 0;  
        default:  return -1;
    }
}

int main(){
    PPilha infixa = NULL, rev = NULL, aux = NULL, posfixa = NULL, saida = NULL;
    char c, k;
    int ch;                
    int valida = 1;

    printf("Digite a expressao infixa: ");
    while((ch = getchar()) != '\n' && ch != EOF){
        if(ch != ' '){
            infixa = Push(infixa, (char) ch);
        }
    }

    while(vazia(infixa) == 0){
        infixa = Pop(infixa, &c);
        rev = Push(rev, c);
    }

    while(vazia(rev) == 0 && valida){
        rev = Pop(rev, &c);                  /* c = proximo caractere da expressao */
        if(c == '('){
            aux = Push(aux, c);
        }
        else if(isalnum((unsigned char) c)){ 
            posfixa = Push(posfixa, c);
        }
        else if(c == ')'){
            while(vazia(aux) == 0 && aux->info != '('){
                aux = Pop(aux, &k);
                posfixa = Push(posfixa, k);
            }
            if(vazia(aux) == 0){           
                aux = Pop(aux, &k);      
            }
            else{
                valida = 0;               
            }
        }
        else{                                
            while(vazia(aux) == 0 && prioridade(aux->info) >= prioridade(c)){
                aux = Pop(aux, &k);
                posfixa = Push(posfixa, k);
            }
            aux = Push(aux, c);
        }
    }

    
    while(valida && vazia(aux) == 0){
        aux = Pop(aux, &k);
        if(k == '('){
            valida = 0;
        }
        else{
            posfixa = Push(posfixa, k);
        }
    }

    if(valida){
        while(vazia(posfixa) == 0){       
            posfixa = Pop(posfixa, &c);
            saida = Push(saida, c);
        }
        printf("Posfixa: ");
        while(vazia(saida) == 0){
            saida = Pop(saida, &c);
            printf("%c", c);
        }
        printf("\n");
    }
    else{
        printf("Expressao invalida: parenteses mal posicionados\n");
    }

    infixa = libera(infixa); 
    rev = libera(rev); 
    aux = libera(aux);
    posfixa = libera(posfixa); 
    saida = libera(saida);

    if(valida){ //Ou equivalente a tudo isso:  return valida ? 0 : 1;
        return 0;
    }
    else{
        return 1;
    }
    
}