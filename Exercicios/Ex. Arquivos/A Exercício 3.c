/*Peça para o usuário digitar 2 palavras. Leia um arquivo e copie-o para outro arquivo 
substituindo todas as ocorrências da primeira palavra pela segunda palavra. 
Pode ignorar as pontuações do texto para facilitar a solução. */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(){
    char primpalavra[100], segpalavra[100], arqpalavra[100];
    FILE *arquivoLeitura;
    FILE *arquivoSubs;
    arquivoLeitura = fopen("entrada.txt", "r");
    arquivoSubs = fopen("saida.txt", "w");
    if(arquivoLeitura == NULL){
        printf("Erro ao abrir arquivo de Leitura\n");
        exit(1);
    }
    if(arquivoSubs == NULL){
        printf("Erro ao abrir arquivo de Substituição\n");
        exit(1);
    }
    printf("Digite a palavra a ser buscada:\n");
    scanf("s", &primpalavra);
    printf("Digite a palavra para substituição\n");
    scanf("%s", &segpalavra);

    while(fscanf(arquivoLeitura, "%s", arqpalavra) == 1){
        if(strcmp(arqpalavra, primpalavra) == 0)
            fprintf(arquivoSubs, "%s ", segpalavra);
        else
            fprintf(arquivoSubs, "%s ", arqpalavra);
    }

    fclose(arquivoLeitura);
    fclose(arquivoSubs);
    return 0;
}