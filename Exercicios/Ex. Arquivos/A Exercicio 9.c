/*Crie um arquivo com a matrícula, o nome e a nota. 
Solicite uma matrícula e mostre os dados do aluno correspondente.*/

#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *cadastro;
    cadastro = fopen("cadastro.txt", "w");
    if(cadastro == NULL){
        printf("Erro ao abrir o arquivo de cadastrow.\n");
        exit(1);
    }

    int matriculaS, matriculaD; 
    float nota;
    char nome[50];

    fprintf(cadastro, "%d %s %.1f\n", 185301, "Mateus", 9.6);
    fprintf(cadastro, "%d %s %.1f\n", 185741, "Enzo", 10.0);
    fprintf(cadastro, "%d %s %.1f\n", 178546, "Miguel", 8.5);
    fclose(cadastro);

    printf("Digite a matrícula do aluno: ");
    scanf("%d", &matriculaD);

    cadastro = fopen("cadastro.txt", "r");
    if(cadastro == NULL){
        printf("Erro ao abrir o arquivo de cadastror.\n");
        exit(1);
    }
    
    int encontrado = 0;

    while(encontrado == 0 && fscanf(cadastro, "%d %s %f", &matriculaS, nome, &nota) == 3){
        if(matriculaD == matriculaS){
            printf("Aluno encontrado: %s\n", nome);
            printf("Nota: %.2f\n", nota);
            encontrado = 1;
        }    
    }
    if (!encontrado) 
        printf("Matricula nao encontrada.\n");  

    fclose(cadastro);
    return 0;
}