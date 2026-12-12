#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *Produtos;
    Produtos = fopen("Produtos.txt", "w+");
    if(Produtos == NULL){
        printf("Erro ao abrir o arquivo.\n");
        exit(1);
    }

    int codigo, numero;
    char nome[50];
    float preco;
    int encontrado = 0;

    fprintf(Produtos, "177360\n Cereal\n 12.90\n");
    fprintf(Produtos, "187360\n Arroz\n 7.90\n");
    fprintf(Produtos, "185401\n Feijao\n 7.90\n");
    fprintf(Produtos, "176541\n Biscoito\n 4.25\n");
    fprintf(Produtos, "178459\n Agua\n 3.00\n");

    for(int i = 0; fscanf(Produtos, "%d\n %s\n %f\n", &codigo, nome, &preco) == 3; i++){
              
    }
}