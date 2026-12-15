#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int info;
    struct no *prox;
}TNo;
typedef TNo *PNo;

typedef struct fila{
    PNo ini;
    PNo fim;
}TFila;
typedef TFila *PFila;

PFila cria(){
    PFila novo = (PFila) malloc(sizeof(TFila));
    if(novo == NULL) return NULL;
    novo->ini = novo->fim = NULL;
    return novo;
}

PFila inserir(PFila f, int v){
    PNo novo = (PNo) malloc(sizeof(TNo));
    if(novo == NULL) return f;
    novo->info = v;
    novo->prox = NULL;
    if(f->fim != NULL){ //Fila com pelo menos 1 elemento
        f->fim->prox = novo;
        f->fim = novo;
    }
    else{ //Fila vazia
        f->ini = f->fim = novo;
    }
    return f;
}

PFila remover(PFila f, int *v){
    if(f->ini == NULL) return f;
    else{
        PNo p = f->ini;
        *v = p->info;
        f->ini = p->prox; //Ou f->ini = f->ini->prox
        if(f->ini == NULL) f->fim = NULL; //Se fila ficou vazia
        free(p); 
    }
    return f;
}

void libera(PFila f){
    PNo p = f->ini;
    while(p != NULL){
        PNo aux = p->prox;
        free(p);
        p = aux;
    }
    free(f);
}

void imprime(PFila f){
    PNo p;
    if(f->ini == NULL) printf("Fila vazia\n");
    else{
        for(p = f->ini; p != NULL; p = p->prox){
            printf("%d ", p->info);
        }
        printf("\n");
    }
}


PFila Separa_Pares_Impares(PFila f, PFila *f_par, PFila *f_impares){
    int n; 
    *f_par = cria(); //Devo criar antes de verificar e do return, assim a função irá retorná-los como vazios
    *f_impares = cria();
    if(*f_par == NULL) return f;
    if(*f_impares == NULL) return f;
    while(f->ini != NULL){ 
        remover(f, &n);
        if(n % 2 == 0){ //É par
            inserir(*f_par, n); //Não precisa guardar em f_par = inserir(...), função já retorna f
        }
        else{
            inserir(*f_impares, n); //Só guardo se mudo o f(não estou falando dos campos internos)
        }
    }
    return f;
}

int main(){
    PFila f = cria();
    PFila f_par = NULL;
    PFila f_impares = NULL;

    if(f == NULL) return 1;

    inserir(f, 4);
    inserir(f, 7);
    inserir(f, 2);

    Separa_Pares_Impares(f, &f_par, &f_impares);

    printf("f: "); imprime(f);
    printf("Pares: "); imprime(f_par);
    printf("Impares: "); imprime(f_impares);

    if(f_par != NULL) libera(f_par);
    if(f_impares != NULL) libera(f_impares);
    libera(f);
    return 0;
}