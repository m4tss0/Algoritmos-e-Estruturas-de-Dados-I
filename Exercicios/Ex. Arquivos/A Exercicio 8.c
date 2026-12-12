/*Crie um arquivo com a palavra ABCDEFGHIJ. Reposicione o ponteiro na quarta posição 
e substitua os próximos três caracteres por XYZ*/

#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *arquivo;
    arquivo = fopen("texte.txt", "w");
    if(arquivo == NULL){
        printf("Erro ao abrir arquivo para escrita.\n");
        exit(1);
    }
    fprintf(arquivo, "ABCDEFGHIJ\n");
    fseek(arquivo, 3, SEEK_SET);
    fprintf(arquivo, "XYZ");
    fclose(arquivo);
    return 0;
}