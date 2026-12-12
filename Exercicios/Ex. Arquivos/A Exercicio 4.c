/*Leia números de um arquivo, armazene-os em um vetor, ordene-os (usando qualquer algoritmo)
e grave o resultado no mesmo arquivo inicial.*/

#include <stdio.h>
#include <stdlib.h>

void ordenar(int *v, int n){
    for(int i = 1; i < n; i++){
        int comp = v[i];
        int j = i - 1;
        while(j>= 0 && v[j] > comp){
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = comp;
    }
}

int main(){

    int *v = NULL;
    int n = 0;
    int x = 0;


    FILE *arquivo;
    arquivo = fopen("texto.txt", "r");
    if(arquivo == NULL){
        printf("Erro ao abrir o arquivo para leitura.\n");
        exit(1);
    }

    while(fscanf(arquivo, "%d", &x) == 1){
        n++;
    } 

    if(n==0){
        printf("O arquivo esta vazio.\n");
        fclose(arquivo);
        return 0;
    }

    rewind(arquivo);

    v = malloc(n * sizeof(int));
    if(v == NULL){
        printf("Erro ao alocar memoria.\n");
        fclose(arquivo);
        exit(1);
    }

    for(int i = 0; i < n; i++){
        fscanf(arquivo, "%d", &v[i]);
    }

    fclose(arquivo);

    ordenar(v, n);

    arquivo = fopen("texto.txt", "w");
    if(arquivo == NULL){
        printf("Erro ao abrir arquivo para escrita\n");
        free(v);
        exit(1);
    }

    for(int i = 0; i < n; i++){
        fprintf(arquivo, "%d\n", v[i]);
    }

    fclose(arquivo);
    free(v);
    return 0;
}
