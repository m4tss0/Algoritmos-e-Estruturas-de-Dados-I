#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    char tipo;
    struct No *prox;
}TNo;
typedef TNo *PNo;

typedef struct fila{
    PNo ini;
    PNo fim;
}TFila;
typedef TFila *PFila;

PFila cria(){
    PFila f = (PFila) malloc(sizeof(TFila));
    if(f == NULL) return NULL;
    f->ini = f->fim = NULL;
    return f;
}

void verifica_prioridade(PFila f, PNo *p){ //Só entra se for Prioritário
    *p = f->ini;
    while((*p)->prox != NULL && (*p)->prox->tipo != 'O'){
        *p = (*p)->prox;
    }
}

PFila insere(PFila f, char t){
    PNo p = NULL;
    PNo novo = (PNo) malloc(sizeof(TNo));
    if(novo == NULL) return f;
    novo->tipo = t;
    if(f->ini == NULL){
        f->ini = f->fim = novo;
        novo->prox = NULL;
        return f;
    }
    if(novo->tipo == 'P'){
        verifica_prioridade(f, &p);
        if(p->tipo == 'O'){ //Sem prioritários na fila, vou inserir esse no começo
            novo->prox = f->ini;
            f->ini = novo;
        }
        else{ //Insere após o último prioritário identificado
            if(p->prox == NULL){
                novo->prox = NULL;
                p->prox = novo;
                f->fim = novo;
            }
            else{
                novo->prox = p->prox;
                p->prox = novo;
            } 
        }

    }
    else{ //Tipo diferente 'P'
        novo->prox = NULL;
        f->fim->prox = novo;
        f->fim = novo;
    }
    return f;
}

PFila remover(PFila f, char *t){
    if(f->ini == NULL) return NULL;
    else{
        PNo p = f->ini;
        *t = p->tipo;
        f->ini = f->ini->prox;
        if(f->ini == NULL) f->fim = NULL;
        free(p);
    }
    return f;
}

void imprime(PFila f){
    if(f->ini == NULL){
        printf("Fila vazia\n");
    }
    else{
        PNo p;
        printf("Começo da fila:\n");
        for(p = f->ini; p != NULL; p = p->prox){
            printf("Pessoa %c\n", p->tipo);
            printf("----------\n");
        }
        printf("Fim da fila\n");
    }
}

void libera(PFila f){
    PNo p, aux; p = f->ini;
    while(p != NULL){
        aux = p->prox;
        free(p);
        p = aux;
    }
    free(f);
}

int vazia(PFila f){
    return(f->ini == NULL);
}

int main(){
    PFila f = cria();
    PFila r = NULL;
    if(f == NULL) return 1;
    int opcao; char t;

    do{
        printf("===== Sistema de Entrada e Atendimento =====\n");
        printf("1 - Inserir Pessoa\n");
        printf("2 - Retirar Pessoa e Visualizar fila restante\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        switch(opcao){
            case 1:
                printf("Selecione o tipo de prioridade (Prioritario (P) ou Outros (O)): ");
                scanf(" %c", &t);
                insere(f, t);
                printf("Pessoa inserida na fila com sucesso!\n");
                break;
            case 2:
                r = remover(f, &t);
                if(r == NULL) printf("Fila vazia\n");
                else{ 
                    printf("Pessoa %c removida da fila com sucesso!\n", t);
                    imprime(f);
                }
                break;
            default:
                printf("Opcao invalida!!\n");
        }
    }while(!vazia(f)); //Válido se apertar 2 com a fila vazia
    libera(f);
    return 0;
}