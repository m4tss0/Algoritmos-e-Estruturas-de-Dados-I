#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int tempo_espera;
    int id;
    struct No *prox;
}TNo;
typedef TNo *PNo;

typedef struct Fila{
    PNo ini;
    PNo fim;
}TFila;
typedef TFila *PFila;

PFila inserir(PFila f, int d){
    PNo novo = (PNo) malloc(sizeof(TNo));
    if(novo == NULL){ printf("Erro ao remover paciente\n"); exit (1);}
    novo->id = d;
    novo->tempo_espera = 0;
    novo->prox = NULL;
    if(f->fim != NULL) f->fim->prox = novo;
    else f->ini = novo;
    f->fim = novo;
    return f;
}

PFila remover(PFila f, int *d, int *t){
    if(f->ini == NULL){ printf("Erro ao inserir paciente\n"); exit (1);}
    else{
        PNo p = f->ini;
        *d = p->id;
        *t = p->tempo_espera;
        f->ini = p->prox;
        if(f->ini == NULL) f->fim = NULL;
        free(p);
    }
    return f;
}

PFila cria(){
    PFila f = (PFila) malloc(sizeof(TFila));
    if(f == NULL) return NULL;
    f->ini = f->fim = NULL;
    return f;
}

void libera(PFila f){
    PNo p = f->ini, aux;
    while(p != NULL){ //Poderia ser um for também
        aux = p->prox;
        free(p);
        p = aux;
    }
    free(f);
}

void imprime(PFila f){
    PNo p;
    if(f->ini == NULL){
        printf("Fila vazia\n");
    }
    else{
        printf("== Fila de Pacientes ==\n");
        for(p = f->ini; p != NULL; p = p->prox){
            printf("ID: %d\n", p->id);
            printf("Tempo de Espera: %d\n", p->tempo_espera);
            printf("--------------------\n");
        }
    }
}

PNo peek(PFila f) {
   return f->ini;
}

void incrementa_tempo(PFila f){
    PNo p;
    for(p = f->ini; p != NULL; p = p->prox){
        p->tempo_espera++;
    }
}

int main(){
    PNo p; PFila f; int opcao, i, tempo;
    f = cria();
    if(f == NULL){
        printf("Erro ao alocar memória\n"); return 1;
    }

    do{
        printf("===== Sistema de Atendimento =====\n");
        printf("1 - Inserir Paciente\n");
        printf("2 - Atender Paciente\n");
        printf("3 - Exibir Fila\n");
        printf("0 - Sair\n");
        printf("    Escolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao){
            case 0:
                printf("Saindo do sistema...\n");
                break;
            case 1:
                printf("Digite o ID do paciente: \n");
                scanf("%d", &i);
                inserir(f, i);
                printf("Paciente inserido com sucesso!\n");
                break;
            case 2:
                p = peek(f);
                if(p == NULL){ 
                    printf("Fila vazia\n");
                }
                else{
                    remover(f, &i, &tempo);
                    printf("ID Paciente removido: %d\n", i);
                    printf("Tempo de Espera do paciente: %d\n", tempo);
                    printf("Paciente removido com sucesso!\n");
                }
                break;
            case 3:
                imprime(f);
                break;
            default:
                printf("Opcao Invalida\n");
                break;
        }
        if(opcao == 1 || opcao == 2){
            incrementa_tempo(f);
            imprime(f);
        }
    }while(opcao != 0);
    libera(f);
    return 0;
}