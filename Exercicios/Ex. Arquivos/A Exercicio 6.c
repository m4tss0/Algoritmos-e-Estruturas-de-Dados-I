/*Leia 2 arquivos e verifique se são idênticos. 
Se não forem, mostre a primeira posição em que diferem */

#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *primeiro, *segundo;
    primeiro = fopen("texto1.txt", "r");
    if(primeiro == NULL){
        printf("Erro ao abrir o primeiro arquivo.\n");
        exit(1);
    }
    segundo = fopen("texto2.txt", "r");
    if(segundo == NULL){
        printf("Erro ao abrir o segundo arquivo.\n");
        fclose(primeiro);
        exit(1);
    }

    int c1, c2; //Não char, porque o EOF é um inteiro
    long long int posicao = 0;
    int continuar = 1;
    while((c1 = fgetc(primeiro)) == (c2 = fgetc(segundo)) && c1 != EOF){
        posicao++;
    }
    if(c1 == c2){
        printf("Os arquivos sao iguais\n");
    }
    else{
        printf("Os arquivos diferem na posicao %lld\n", posicao);
    }
    fclose(primeiro);
    fclose(segundo);
    return 0;
}
