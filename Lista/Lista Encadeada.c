#include <stdio.h>
#include <stdlib.h>

//DECLARAÇÃO DA STRUCT

typedef struct lista{
    int info;
    struc lista *prox;
}TLista;

typedef TLista *PLista;

//1 - Busca

PLista lista_busca (PLista l, int v){
    PLista p;
    for(p = l; p != NULL && p->info != v; p = p->prox);
    return p;
}

//2 - Remoção

PLista lista_remove (PLista l, int v){
    PLista ant;
    PLista p;
    for(ant = NULL, p = l; p != NULL && p->info != v; ant = p, p = p->prox);

    if(p == NULL)
        return l; /*Não achou, retorna a lista original*/

    if(ant == NULL) /*Caso 1: Elemento único na lista*/
        l = p->prox;
    else
        ant->prox = p->prox;
    free(p);
    return l;
}

//3 - Inserção (Ordenada)

PLista lista_insereOrd (PLista l, int dado){
    PLista novo, ant, paux;
    //Alocação do novo nó
    novo = (PLista) malloc (sizeof(TLista));
    novo->info = dado;
    //Localização da posição que vai inserir
    for(ant = NULL, paux = l; paux != NULL && paux->info < dado; ant = paux, paux = paux->prox);

    if(ant == NULL){ /*Se o anterior não existe, insere na 1ª posição */
        novo->prox = l;
        return(novo);
    }
    
    novo->prox = ant->prox; /*Senão, elemento inserido no meio da lista*/
    ant->prox = novo;
    return l;
}

//4 - Impressão

void lista_imprime (PLista l){
    if(l == NULL){
        printf("Lista vazia\n");
        return;
    }
    PLista p = l;
    do{  //Se utilizasse while ou for não precisaria do if
        printf("%d ", p->info);
        p = p->prox;
    } while(p != NULL);
}

//5 - Liberação

PLista lista_libera (PLista l){
    if(l == NULL) return;
    PLista p = l;
    while(p != NULL){
        l = p->prox;
        free(p);
        p = l;
    }
    return NULL; //Para evitar que l aponte para memória liberada
    //Na main, chamar l = lista_libera(l) para atribuir OU usar void lista_libera(PLista *l)
}


//IMPLEMENTAÇÕES RECURSIVAS:

//1.1 - Busca
PLista busca_rec (PLista l, int v){
    if(l == NULL) return NULL;
    if(l->info == v){
        return l;
    }
    return busca_rec (l->prox, v);
}


//2.1 - Remoção
PLista retira_rec (PLista l, int v){
    PLista t;
    if(l == NULL) return l;
    if(l->info == v){
        t = l; //Temporário para liberar
        l = l->prox;
        free(t);
    }
    else{
        l->prox = retira_rec(l->prox, v); /*Retira da sub-lista*/
    }
    return l;
}

//4.1 - Impressão

void imprime_rec (PLista l){
    if(l == NULL) return;
    printf("%d\n", l->info);
    imprime_rec (l->prox);
}

//5.1 - Liberação 

void libera_rec (PLista l){
    if(l == NULL) return;
    PLista prox = l->prox; //Pode dar free l, pois a próxima chamada possui o próprio l
    free(l);
    libera_rec (prox);
}

void libera_rec2(PLista l) {  //Versão que libera a sub-lista primeiro
    if (l != NULL) {
        libera_rec(l->prox);      /* libera o resto primeiro */
        free(l);                  /* depois libera este nó */
    }
}

//EXERCÍCIO SLIDE 

int lista_igual(PLista l1, PLista l2){
    PLista p1 = l1, p2 = l2;
    int i = 0;
    while(p1 != NULL && p2 != NULL){
        if(p1->info != p2->info){
            printf("Listas diferem na posicao %d\n", i);
            return 0;
        }
        p1 = p1->prox;
        p2 = p2->prox;
        i++;
    }
    if(p1 != NULL && p2 != NULL){
        printf("Listas iguais!\n");
        return 0;
    }
    printf("Listas iguais!\n");
    return 1;
}

int lista_igual_rec(PLista l1, PLista l2){
    if(l1 == NULL && l2 == NULL) return 1;
    if(l1 == NULL || l2 == NULL) return 0;
    if(l1->info != l2->info) return 0;
    return lista_igual_rec(l1->prox, l2->prox);
}

//EXERCÍCIO SLIDE

PLista move_elem(PLista l, int pos1, int pos2){
    PLista ant = NULL
    PLista p = l;
    int i;

    for(i = 0; p->info != pos1){
        ant = p; 
        p = p->prox;
    }
    if(p == NULL) return l

    if(ant == NULL) l = p->prox; /*era a cabeça da lista*/
    else ant->prox = p->prox;

    if(pos2 == 0){ /*um nó solto*/
        p->prox = l;
        l = p;
    }
    else{
        PLista q = l /*andar até nó da pos2-l*/
        for(i = 0; i < pos2 - 1 && q->prox != NULL; i++){
            q = q->prox;
        }
        p->prox = q->prox;
        q->prox = p
    }
    return l;
}

