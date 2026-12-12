/*Implemente compressão básica (Run-Length Encoding) lendo os dados a serem comprimidos a partir de um arquivo. Comprima palavra por palavra. 
• Ex: aaaabb → 4a2b 
• Salve outro arquivo
Implemente também a descompressão: leia o arquivo comprimido cria- do e crie um terceiro arquivo com a descompressão.*/

#include <stdio.h>
#include <stdlib.h>

void comprimir(FILE *texto, FILE *comprimido){
    char palavra[100];
    while(fscanf(texto, "%s ", palavra) == 1){
        int i = 0;
        while(palavra[i] != '\0'){
            int j = i;
            while(palavra[j] == palavra[i]){
                j++;
            }
            int contagem = j - i;
            fprintf(comprimido, "%d%c ", contagem, palavra[i]);
            i = j;
        }
    }
    fprintf(comprimido, "\n");
}

void descomprimir(FILE *comprimido, FILE *descomprimido){
    char palavra[100];
    while(fscanf(comprimido, "%s ", palavra) == 1){
        int i = 0, num = 0;
        char c;
        while(palavra[i] != '\0'){
            if(palavra[i] >= '0' && palavra[i] <= '9'){
                num = num *10 + (palavra[i] - '0');
            }
            else{
                c = palavra[i];
                for(int j = 0; j < num; j++){
                    fprintf(descomprimido, "%c", c);
                }
                num = 0;
            }
            i++;
        }
    }
}

int main(void){
    FILE *texto, *comprimido, *descomprimido;
    
    texto = fopen("texto.txt", "r");
    if(texto == NULL){
        printf("Erro ao abrir o arquivo de texto.\n");
        exit(1);
    }
    comprimido = fopen("textocomprimido.txt", "w+");
    if(comprimido == NULL){
        printf("Erro ao abrir o arquivo de compressao.\n");
        fclose(texto);
        exit(1);
    }
    descomprimido = fopen("textodescomprimido.txt", "w");
    if(descomprimido == NULL){
        printf("Erro ao abrir o arquivo de texto de descompressao.\n");
        fclose(texto);
        fclose(comprimido);
        exit(1);
    }

    comprimir(texto, comprimido);
    descomprimir(comprimido, descomprimido);

    fclose(texto);
    fclose(comprimido);
    fclose(descomprimido);
}