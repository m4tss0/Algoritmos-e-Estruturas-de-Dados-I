/* O seguinte método para codificar despachos diplomáticos foi adotado: 
Primeira etapa – todas sequências não-vogais incluindo o espaço em branco e os caracteres de pontuação são invertidas; 
Segunda etapa - a mensagem inteira resultante é invertida dando origem à mensagem codificada. 
Por exemplo, a mensagem original PROBLEMAS HIPER-INTERESSANTES. 
Passa a ser: RPOLBEMAH SIPE-RITNERESSATNE.S após a primeira etapa. 
A seguir, na segunda etapa ela é codificada como: S.ENTASSERENTIR-EPIS HAMEBLOPR*/

#include <stdio.h>
#include <stdlib.h>

typedef struct pilha{
    char info;
    struct pilha *prox;
}TPilha;
typedef TPilha *PPilha;

int vazia(PPilha pilha){
    return pilha == NULL; // Primeiro compara pilha == NULL (1 se iguais), depois o return devolve esse valor
}

PPilha Push(PPilha pilha, char i){
    PPilha novo = (PPilha) malloc(sizeof(TPilha));
    if(novo == NULL) return pilha;
    novo->info = i;
    novo->prox = pilha; //liga no antigo topo
    return novo; //novo nó é o topo agora
}


PPilha Pop(PPilha pilha, char *v){ 
    PPilha p = pilha;
    if(pilha == NULL) return pilha;
    *v = p->info;
    pilha = p->prox; 
    free(p); // Ponteiro auxiliar para destruir nó
    return pilha;
}


int main(){
    char c, k; int opcao;
    PPilha original, reversa, segreversa, e1;
    
    printf("Digite 1 para codificar e 2 para decodificar: ");
    scanf("%d%*c", &opcao);   /* %d lê o número; %*c lê UM caractere e descarta, pois aqui lemos o enter (\n), logo o laço nem entra a seguir do case */
    switch(opcao){
        case 1:
            original = NULL; reversa = NULL; segreversa = NULL; e1 = NULL;
            printf("Digite a mensagem a ser codificada: ");
            while((c = getchar()) != '\n'){
                original = Push(original, c);
            }
            while(vazia(original) == 0){ //Desempilha origem inteira para a reversa
                original = Pop(original, &c);
                reversa = Push(reversa, c);
            }
            while(vazia(reversa) == 0){
                reversa = Pop(reversa, &c);
                if(c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U' || c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'){
                    while(vazia(segreversa) == 0){  //Despejo o trecho acumulado antes da vogal
                        segreversa = Pop(segreversa, &k);
                        e1 = Push(e1, k);
                    }
                    e1 = Push(e1, c); //Empilha a vogal 
                }
                else{
                    segreversa = Push(segreversa, c); //É consoante, acumula no trecho reverso 
                }
            }
            while(vazia(segreversa) == 0){  //Caso em que termina em consoantes
                    segreversa = Pop(segreversa, &c);
                    e1 = Push(e1, c);
            }
            while(vazia(e1) == 0){ //Desempilha a pilha final decodificada
                e1 = Pop(e1, &k);
                printf("%c", k);
            }
            break;
        case 2:
        
    }
}
