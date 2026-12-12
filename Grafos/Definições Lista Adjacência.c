/*Política A: listas ordenadas por vizinho. Toda aresta entra com atribui.

atribui, busca, imprime (matriz) e libera funcionam.
Evita aresta repetida (se já existe, só troca o peso).

Política B: ordem arbitrária. Toda aresta entra com o seu insere (no final).

Os slides de grafos permitem isso: "os vértices da lista podem ser guardados de forma arbitrária" (slide 18).
busca e libera funcionam.
imprime (matriz) e atribui deixam de funcionar, pois assumem lista ordenada.
Não verifica repetição: ler a mesma aresta duas vezes cria dois nós.*/

/*O que renomear (opcional)

Só nomes, sem mudar a lógica:

m → g, i → u, j → v, lin → n.
O campo col pode virar viz, mas aí tem que trocar em todo lugar.*/

// Representação de Lista de Adjacência: Usa funções das matrizes esparsas

#define MAX_LINHA 100              // aqui: no máximo 100 vértices
typedef struct no *pme;
struct no {
    int coluna, valor;                  // col = vizinho (destino), val = peso (≠ 0)
    pme prox;                      // próximo vizinho
};
typedef pme matriz[MAX_LINHA];     // g[i] = 1º nó da lista de vizinhos de i

// 1. Inicializa

pno *cria_grafo(int n) {
    int i;

    pno *adj = (pno *) malloc(n * sizeof(pno));   // espaço para n ponteiros
    if (adj == NULL) {                            // malloc falhou (sem memória)
        printf("Erro: memoria insuficiente\n");
        exit(1);
    }

    for (i = 0; i < n; i++)
        adj[i] = NULL;                            // lista vazia = sem vizinhos
    return adj;                                   // entrega o vetor para quem chamou
}

// 2. Busca / Imprime / Libera / Atribui -- IDÊNTICAS À MATRIZES ESPARSAS

// 3. Inserir e Remover Arestas

/* Direcionado: só u->v. */
void insereArestaDir(matriz g, int u, int v, int peso) {
    atribui(g, u, v, peso);
}

/* Não direcionado: u->v E v->u (slide 19: "são armazenadas as duas direções"). */
void insereArestaNaoDir(matriz g, int u, int v, int peso) {
    atribui(g, u, v, peso);        // u enxerga v
    if (u != v)                    // laço (u,u) não precisa duplicar
        atribui(g, v, u, peso);    // v enxerga u
}

void removeArestaDir(matriz g, int u, int v) {
    atribui(g, u, v, 0);
}

void removeArestaNaoDir(matriz g, int u, int v) {
    atribui(g, u, v, 0);
    if (u != v) atribui(g, v, u, 0);
}

// 4. Existe Arestas

int existeAresta(matriz g, int u, int v) {
    return consulta(g, u, v) != 0;   // consulta devolve 0 quando não há nó
}

// 5. Graus

/* Grau de SAÍDA de u: nº de arestas que saem de u = tamanho da lista g[u]. */
int grauSaida(matriz g, int u) {
    int c = 0;
    for (pme p = g[u]; p != NULL; p = p->prox)   // percorre os sucessores
        c++;
    return c;
}

/* Grau de ENTRADA de v: nº de arestas que chegam em v.
   A lista de v NÃO diz isso: é preciso varrer TODAS as listas. */
int grauEntrada(matriz g, int n, int v) {
    int c = 0;
    for (int i = 0; i < n; i++)                  // cada vértice de origem
        for (pme p = g[i]; p != NULL; p = p->prox)
            if (p->col == v)                     // alguém aponta para v
                c++;
    return c;
}

/* Grau (direcionado) = entrada + saída (slide 9). */
int grauDir(matriz g, int n, int v) {
    return grauEntrada(g, n, v) + grauSaida(g, v);
}