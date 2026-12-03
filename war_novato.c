#include <stdio.h>
#include <string.h>

#define TOTAL_TERRITORIOS 5

/* Criacao da struct Territorio conforme especificacao */
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

static void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta caracteres restantes no buffer */
    }
}

int main(void) {
    Territorio territorios[TOTAL_TERRITORIOS];

    printf("=== CADASTRO DE TERRITORIOS ===\n");

    /* Cadastro dos 5 territorios */
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        printf("\nDigite o NOME do %dº Territorio: ", i + 1);
        scanf("%29s", territorios[i].nome);
        limparBuffer();

        printf("Digite a COR do %dº Territorio: ", i + 1);
        scanf("%9s", territorios[i].cor);
        limparBuffer();

        printf("Digite a quantidade de TROPAS do %dº Territorio: ", i + 1);
        while (scanf("%d", &territorios[i].tropas) != 1 || territorios[i].tropas < 0) {
            printf("Valor invalido! Digite um numero inteiro nao negativo para as tropas: ");
            limparBuffer();
        }
        limparBuffer();
    }

    printf("\nParabens! Voce CONCLUIU O CADASTRO DOS TERRITORIOS.\n");
    printf("Aqui esta a LISTAGEM COMPLETA:\n\n");
    printf("%-30s %-12s %s\n", "Nome", "Cor", "Tropas");
    printf("--------------------------------------------------------\n");

    /* Exibicao dos dados registrados */
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        printf("%-30s %-12s %d\n",
               territorios[i].nome,
               territorios[i].cor,
               territorios[i].tropas);
    }

    return 0;
}
