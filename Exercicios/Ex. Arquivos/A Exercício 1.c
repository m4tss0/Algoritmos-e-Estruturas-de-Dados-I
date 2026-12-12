/*Conte quantas palavras existem em um arquivo texto 
(considere separação por espaços e quebras de linha) */

#include <stdio.h>
#include <stdlib.h>

int main(){
    int cont = 0;
    char palavra[100];
    FILE *arquivo;
    arquivo = fopen("arquivo.txt", "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo.\n");
        exit(1);
    }
    while(fscanf(arquivo, "%s", palavra) == 1){
        cont++;
    }    
    printf("Número de palavras no arquivo: %d\n", cont);
    fclose(arquivo);
    return 0;
}