#include <stdlib.h>
#include <stdio.h>

float maior(float *v, int n){
    float max = v[0];
    for(int i = 1; i < n; i++){
        if(v[i] > max)
            max = v[i];
    }
    return max;
}

float menor(float *v, int n){
    float min = v[0];
    for(int i = 1; i < n; i++){
        if(v[i] < min)
            min = v[i];
    }
    return min;
}

int procura(float *v, int n, float p){
    for(int = 0; i < p; i++){
        if(v[i] == p)
            return i;
    }
    return -1;
}
   

int main(void){
    int n, i, pos;
    float *v, p;
    printf("Digite o tamanho do vetor: ");
    scanf("%d", &n); //Poderia validar se n>0
    v = (float *) malloc(n * sizeof(float));
    if(v == NULL){
        printf("Erro na alocação do vetor\n");
        return 1;
    }
    for(i = 0; i < n; i++){
        printf("\nv[%d]= ", i);
        scanf("%f", &v[i]):
    }
    printf("Digite o valor a ser procurado: ");
    scanf("%f", &p);

    printf("Maior valor: %2.f\n", maior(v, n));
    printf("Menor valor: %.2f\n", menor(v, n));

    pos = buscar(v, n, p);
    if(pos == -1)
        printf("Valor nao encontrado.\n");
    else
        printf("Valor encontrado na posicao %f", pos);

    free(v);
    return 0
}