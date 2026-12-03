#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 10

// Struct do Item da Mochila
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Struct para Lista Encadeada (caso queira expandir depois)
typedef struct No {
    Item dados;
    struct No* proximo;
} No;

/* Protótipos das Funções */
void ordenarItensPorNome(Item mochila[], int tamanho);
int buscaSequencialIterativa(Item mochila[], int tamanho, const char* nomeBuscado);
int buscaSequencialRecursivaAux(Item mochila[], int indice, int tamanho, const char* nomeBuscado);
int buscaSequencialRecursiva(Item mochila[], int tamanho, const char* nomeBuscado);
int buscaBinariaIterativa(Item mochila[], int tamanho, const char* nomeBuscado);
int buscaBinariaRecursivaAux(Item mochila[], int inicio, int fim, const char* nomeBuscado);
int buscaBinariaRecursiva(Item mochila[], int tamanho, const char* nomeBuscado);
void exibirItem(Item it, int posicao);

// Ordenação (Bubble Sort) necessária antes de executar a Busca Binária
void ordenarItensPorNome(Item mochila[], int tamanho) {
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - i - 1; j++) {
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                Item temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
}

// 1. Busca Sequencial Iterativa
int buscaSequencialIterativa(Item mochila[], int tamanho, const char* nomeBuscado) {
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(mochila[i].nome, nomeBuscado) == 0) {
            return i;
        }
    }
    return -1;
}

// 2. Busca Sequencial Recursiva
int buscaSequencialRecursivaAux(Item mochila[], int indice, int tamanho, const char* nomeBuscado) {
    if (indice >= tamanho) {
        return -1;
    }
    if (strcmp(mochila[indice].nome, nomeBuscado) == 0) {
        return indice;
    }
    return buscaSequencialRecursivaAux(mochila, indice + 1, tamanho, nomeBuscado);
}

int buscaSequencialRecursiva(Item mochila[], int tamanho, const char* nomeBuscado) {
    return buscaSequencialRecursivaAux(mochila, 0, tamanho, nomeBuscado);
}

// 3. Busca Binária Iterativa (Exige vetor ordenado)
int buscaBinariaIterativa(Item mochila[], int tamanho, const char* nomeBuscado) {
    int inicio = 0;
    int fim = tamanho - 1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;
        int comparacao = strcmp(mochila[meio].nome, nomeBuscado);

        if (comparacao == 0) {
            return meio;
        } else if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

// 4. Busca Binária Recursiva (Exige vetor ordenado)
int buscaBinariaRecursivaAux(Item mochila[], int inicio, int fim, const char* nomeBuscado) {
    if (inicio > fim) {
        return -1;
    }

    int meio = inicio + (fim - inicio) / 2;
    int comparacao = strcmp(mochila[meio].nome, nomeBuscado);

    if (comparacao == 0) {
        return meio;
    } else if (comparacao < 0) {
        return buscaBinariaRecursivaAux(mochila, meio + 1, fim, nomeBuscado);
    } else {
        return buscaBinariaRecursivaAux(mochila, inicio, meio - 1, nomeBuscado);
    }
}

int buscaBinariaRecursiva(Item mochila[], int tamanho, const char* nomeBuscado) {
    return buscaBinariaRecursivaAux(mochila, 0, tamanho - 1, nomeBuscado);
}

void exibirItem(Item it, int posicao) {
    if (posicao != -1) {
        printf("\n[ENCONTRADO na posicao %d] Nome: %s | Tipo: %s | Qtd: %d\n",
               posicao, it.nome, it.tipo, it.quantidade);
    } else {
        printf("\n[NAO ENCONTRADO] O item nao esta na mochila.\n");
    }
}

int main() {
    Item mochila[MAX_ITENS] = {
        {"Corda", "Ferramenta", 1},
        {"Lanterna", "Equipamento", 1},
        {"Agua", "Suprimento", 3},
        {"Faca", "Arma", 1},
        {"Bandagem", "Medico", 5}
    };
    int totalItens = 5;
    int opcao;
    char termoBusca[30];

    do {
        printf("\n=== MOCHILA DA ILHA (NIVEL AVENTUREIRO) ===\n");
        printf("1. Listar itens da mochila\n");
        printf("2. Busca Sequencial Iterativa\n");
        printf("3. Busca Sequencial Recursiva\n");
        printf("4. Busca Binaria Iterativa (Ordena automaticamente)\n");
        printf("5. Busca Binaria Recursiva (Ordena automaticamente)\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpa o '\n' do buffer

        switch (opcao) {
            case 1:
                printf("\n--- Itens na Mochila ---\n");
                for (int i = 0; i < totalItens; i++) {
                    printf("%d. %s (%s) - Qtd: %d\n", i, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
                }
                break;

            case 2:
            case 3:
            case 4:
            case 5:
                printf("Digite o nome do item para buscar: ");
                fgets(termoBusca, sizeof(termoBusca), stdin);
                termoBusca[strcspn(termoBusca, "\n")] = '\0'; // Remove quebra de linha

                int pos = -1;
                if (opcao == 2) {
                    pos = buscaSequencialIterativa(mochila, totalItens, termoBusca);
                } else if (opcao == 3) {
                    pos = buscaSequencialRecursiva(mochila, totalItens, termoBusca);
                } else if (opcao == 4) {
                    ordenarItensPorNome(mochila, totalItens);
                    pos = buscaBinariaIterativa(mochila, totalItens, termoBusca);
                } else if (opcao == 5) {
                    ordenarItensPorNome(mochila, totalItens);
                    pos = buscaBinariaRecursiva(mochila, totalItens, termoBusca);
                }

                exibirItem(pos != -1 ? mochila[pos] : (Item){"", "", 0}, pos);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
