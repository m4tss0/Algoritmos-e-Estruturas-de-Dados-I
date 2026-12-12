//Peça uma palavra ao usuário e verifique quantas vezes ela aparece em um arquivo.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){
    int cont = 0;
    char palavrabusca[100];
    char palavraarquivo[100];
    FILE *arquivo;
    arquivo = fopen("arquivo.txt", "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo\n");
        exit(1);
    }
    printf("Digite uma palavra para buscar no arquivo: ");
    scanf("%s", palavrabusca);
    while(fscanf(arquivo, "%s", palavraarquivo) == 1){
        if(strcmp(palavrabusca, palavraarquivo) == 0){
            cont++;
        }
    }
    printf("A palavra '%s' aparece %d vezes no arquivo.\n", palavrabusca, cont);
    fclose(arquivo);
    return 0;
}