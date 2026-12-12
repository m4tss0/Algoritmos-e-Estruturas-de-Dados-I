#include <stdio.h>

int main(void) {
    FILE *cadastro;
    int codigoS, codigoB, encontrado = 0;
    float salario;
    char nome[50];

    /* cria o arquivo */
    cadastro = fopen("cadastro.txt", "w");
    if (cadastro == NULL) {
        printf("Erro ao criar o arquivo.\n");
        return 1;
    }
    fprintf(cadastro, "%d %s %8.2f\n", 185301, "Mateus", 1390.90);
    fprintf(cadastro, "%d %s %8.2f\n", 187360, "Miguel", 1500.00);
    fprintf(cadastro, "%d %s %8.2f\n", 185401, "Enzo", 1200.00);
    fclose(cadastro);

    /* reabre preservando o conteúdo */
    cadastro = fopen("cadastro.txt", "r+");
    if (cadastro == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    printf("Digite o codigo do funcionario: ");
    scanf("%d", &codigoB);

    while (encontrado == 0 && fscanf(cadastro, "%d %s %f", &codigoS, nome, &salario) == 3) {
        if (codigoB == codigoS) {
            encontrado = 1;
        }
    }

    if (encontrado == 0) {
        printf("Funcionario nao encontrado.\n");
    } else {
        printf("Funcionario: %s\n", nome);
        printf("Salario atual: %.2f\n", salario);
        printf("Digite o novo salario: ");
        scanf("%f", &salario);

        fseek(cadastro, -8, SEEK_CUR);          /* volta 8 caracteres */
        fprintf(cadastro, "%8.2f", salario);    /* sobrescreve o salário */

        printf("Salario atualizado com sucesso!\n");
    }

    fclose(cadastro);
    return 0;
}