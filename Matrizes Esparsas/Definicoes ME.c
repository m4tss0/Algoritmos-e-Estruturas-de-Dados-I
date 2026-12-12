
// 0. Declaração da Matriz Esparsa

#define MAX_LINHA 100          // número máximo de linhas da matriz

typedef struct no *pme;        // "pme" passa a ser o nome de "ponteiro para struct no"
                               // (pme = ponteiro para matriz esparsa). Pode vir antes da
                               // struct ser descrita, porque só estamos criando um ponteiro.
struct no {
    int col, val;              // em que coluna o elemento está e qual o seu valor
    pme prox;                  // endereço do PRÓXIMO elemento não nulo da MESMA linha
};                             // repare: o nó não guarda a linha!

typedef pme matriz[MAX_LINHA]; // "matriz" = vetor de 100 ponteiros.
                               // m[i] aponta para o primeiro nó da linha i.

// 1. Inicialização / Alocação

void inicializa(matriz m, int lin) { //Inicia com lixo a matriz m, então deve "zerar"
    int i;
    for (i = 0; i < lin; i++)   // para cada linha usada...
        m[i] = NULL;            // ...a lista começa vazia (linha só de zeros)
}

// 2. Insere

void insere(matriz m, int i, int j, int val){
    pme novo, p;  //"novo" é o que vou criar; "p" serve para andar o vetor

    novo = (pme) malloc(sizeof(struct no));
    if(novo == NULL){
        printf("Erro de Alocação Dinâmica;\n");
        exit(1);
    }

    novo->col = j;
    novo->val = val;
    novo->prox = NULL;

    if(m[i] == NULL){ //CASO 1: linha i vazia
        m[i] = novo;
    } else{ //CASO 2: linha já tem nós
        p = m[i];
        while(p->prox != NULL){
            p = p->prox;
        }
        p->prox = novo;
    }
}

// 3. Busca

int busca(matriz m, int i, int j){
    pme p = m[i];
    while(p != NULL){
        if(p->col == j)
            return (p->val); //ENCONTROU e retorna o valor da posição
        p = p->prox;
    }
    return 0; //NÃO achou, logo o valor na matriz é 0
}

// 4. Impressão

void imprime(matriz m, int lin, int col){
    int i, j;
    pme p;
    for(i = 0; i < lin; i++){ //Para cada linha
        p = m[i];  //Dedo no primeiro nó da linha
        for(j = 0; j < col; j++){
             if(p != NULL && p->col == j){ //Nó é dessa coluna?
                printf("%5d", p->val); //O "5" usa 5caracteres contíguos para exprimir o número, assim fica na forma de matriz
                p = p->prox;
             }
             else{
                printf("%5d", 0);
             }
        }
        printf("\n"); 
    }
}

// 5. Liberação

void libera(matriz m, int lin){
    int i;
    pme p, aux;
    for(i = 0; i < lin; i++){
        p = m[i];
        while(p != NULL){
            aux = p;
            p = p->prox;
            free(aux);
        }
        m[i] = NULL;
    }
}

// 6. Atribuição (Inserir no meio / Atualizar valor / Retirar nó)

void atribui(matriz m, int i, int j, int val){
    pme ant = NULL, p = m[i], novo;

    while(p != NULL && p->col < j){ //avança enquanto coluna for menor que j
        ant = p;
        p = p->prox;
    } //Aqui p == NULL ou p->col >= j

    if(p != NULL && p->col == j){ //Elemento (i, j) existe
        if(val != 0){   //CASO A: só troca o valor
            p->val = val; 
        }
        else{    //CASO B: tirar o nó da lista
            if(ant == NULL) m[i] = p->prox; //Cabeça da lista vai para 2º
            else ant->prox = p->prox;
            free(p);
        }
        return;
    }

    if(val == 0) //CASO D: não existe e é 0
        return;

    novo = (pme) malloc(sizeof(struct no)); //CASO C: criar nó
    if(novo == NULL){
        printf("Erro: memória insuficiente\n");
        exit(1);
    } 

    novo->col = j;
    novo->val = val;
    novo->prox = p;

    if(ant == NULL) m[i] = novo;
    else ant->prox = novo;
}

// 7. Consulta
int consulta(matriz m, int i, int j) {
    pme p = m[i];                          // dedo no início da linha i
    while (p != NULL && p->col < j)        // avança enquanto a coluna for MENOR que j
        p = p->prox;                       // (a lista é ordenada: pode parar cedo)
    if (p != NULL && p->col == j)          // achou exatamente a coluna j?
        return p->val;                     //   devolve o valor
    return 0;                              // não existe nó: é zero (slide 6)
}