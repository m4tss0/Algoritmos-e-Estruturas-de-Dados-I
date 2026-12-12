// Leia o arquivo texto.txt e informe o número de caracteres, palavras e linhas.

#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *arquivo;
    arquivo = fopen("Texto.txt", "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo para leitura do texto.\n");
        exit(1);
    }

    int numCaracteres = 0, numPalavras = 0, numlinhas = 0;
    char c;
    char linha[100];

    while(fgets(linha, sizeof(linha), arquivo) != NULL){
        numlinhas++;
        for(int i = 0; linha[i] != '\0'; i++){
            numCaracteres++;
            if(linha[i] == ' ' || linha[i] == '\n'){
                numPalavras++;
            }
        }
    }

    fclose(arquivo);
    return 0;
}