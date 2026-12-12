#include <stdio.h>
#include <stdlib.h>

int remove_dup(float v[], int *n){
    int i, j, k;
    int removidos = 0;

    for(i = 0; i < *n; i++){
        j = i + 1;
        while(j < *n){
            if(v[i] == v[j]){
                for(k = j; k < *n - 1; k++){
                    v[k] = v[k + 1];
                }
                (*n)--;
                removidos++;
            } 
            else {
                j++;
            }
        }
    }

    return removidos; //Retorna 0 se não houver elementos duplicados.
}

int main (void){
    int n, i, removidos;
    float *v;

    printf("Quantos elementos no vetor?\n");
    scanf("%d", &n);
    if(n <= 0){
        printf("Tamanho invalido\n"); 
        return 1;
    }
    v = (float *) malloc(n * sizeof(float));
    if(v == NULL){
        printf("Erro de alocacao de memoria.\n"); 
        return 1;
    }

    for(i = 0; i < n; i++){
        printf("v[%d] = ", i);
        scanf("%f", &v[i]);
    }

    removidos = remove_dup(v, &n);

    if(removidos == 0)
        printf("\nNao havia elementos duplicados no vetor.\n");
    else
        printf("\n%d elemento(s) removido(s),\n", removidos);

    printf("Vetor resultante: ");
    for(i = 0; i < n; i++)
        printf("%.2f ", v[i]);
    
    free(v);
    return 0;
}