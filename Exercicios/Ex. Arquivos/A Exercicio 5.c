//Leia um arquivo texto e crie outro removendo linhas repetidas do arquivo lido.

#include <stdio.h>
#include <string.h>

#define TAM 1024

int main(void) {
    FILE *entrada, *saida;
    char linha[TAM], outra[TAM];
    int repetida;

    entrada = fopen("entrada.txt", "r");
    if (entrada == NULL){
        printf("Erro ao abrir arquivo de entrada\n");
        return 1;
    }

    saida = fopen("saida.txt", "w+");
    if (saida == NULL){
        printf("Erro ao abrir arquivo de saida\n");
        fclose(entrada); // Lembrete: Fechar o arquivo de entrada antes de sair
        return 1;
    }
    
    while(fgets(linha, TAM, entrada) != NULL){
        linha[strcspn(linha, "\n")] = '\0'; // Remove o '\n' da linha
        repetida = 0; // Inicializa a variável repetida como 0
        rewind(saida); // Volta para o início do arquivo de saída
        while(!repetida && fgets(outra, TAM, saida) != NULL){
            outra[strcspn(outra, "\n")] = '\0';
            if(strcmp(linha, outra) == 0){
                repetida = 1; // Marca como repetida 
            }
        }    
        if(!repetida){ // if(repetida == 0)
            fseek(saida, 0, SEEK_END); // Vai para o final do arquivo de saída
            fprintf(saida, "%s\n", linha); // Escreve a linha no arquivo de saída
        }

    }

    fclose(entrada);
    fclose(saida);
    return 0;
}