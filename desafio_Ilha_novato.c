#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 10

/* Estrutura que representa cada item armazenado na mochila */
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

/* Remove a quebra de linha '\n' deixada por fgets */
static void removerQuebraLinha(char *texto) {
    texto[strcspn(texto, "\n")] = '\0';
}

/* Limpa caracteres restantes no buffer de entrada após scanf */
static void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descarta caractere residual */
    }
}

/* Lista todos os itens atualmente cadastrados na mochila */
void listarItens(const Item mochila[], int totalItens) {
    printf("\n=== ITENS NA MOCHILA (%d/%d) ===\n", totalItens, MAX_ITENS);

    if (totalItens == 0) {
        printf("A mochila esta vazia no momento.\n");
        return;
    }

    for (int i = 0; i < totalItens; i++) {
        printf("%d. Nome: %s | Tipo: %s | Quantidade: %d\n",
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

/* Insere um novo item na mochila caso haja espaco disponivel */
void inserirItem(Item mochila[], int *totalItens) {
    if (*totalItens >= MAX_ITENS) {
        printf("\nCapacidade maxima atingida (%d itens). Remova um item antes de adicionar outro.\n", MAX_ITENS);
        return;
    }

    Item novoItem;

    printf("\n--- Cadastro de Item ---\n");
    printf("Nome do item (ate 29 caracteres): ");
    if (fgets(novoItem.nome, sizeof(novoItem.nome), stdin) == NULL) {
        printf("Erro ao ler o nome do item.\n");
        return;
    }
    removerQuebraLinha(novoItem.nome);

    if (strlen(novoItem.nome) == 0) {
        printf("O nome do item nao pode ficar vazio.\n");
        return;
    }

    printf("Tipo (ex: arma, municao, cura): ");
    if (fgets(novoItem.tipo, sizeof(novoItem.tipo), stdin) == NULL) {
        printf("Erro ao ler o tipo do item.\n");
        return;
    }
    removerQuebraLinha(novoItem.tipo);

    printf("Quantidade: ");
    if (scanf("%d", &novoItem.quantidade) != 1 || novoItem.quantidade <= 0) {
        printf("Quantidade invalida. Informe um numero inteiro maior que zero.\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();

    mochila[*totalItens] = novoItem;
    (*totalItens)++;

    printf("\nItem '%s' adicionado com sucesso!\n", novoItem.nome);
    listarItens(mochila, *totalItens);
}

/* Remove um item da mochila buscando pelo nome e deslocando os elementos seguintes */
void removerItem(Item mochila[], int *totalItens) {
    if (*totalItens == 0) {
        printf("\nA mochila ja esta vazia. Nao ha itens para remover.\n");
        return;
    }

    char nomeAlvo[30];
    printf("\n--- Remover Item ---\n");
    printf("Digite o nome exato do item que deseja remover: ");
    if (fgets(nomeAlvo, sizeof(nomeAlvo), stdin) == NULL) {
        printf("Erro ao ler o nome do item.\n");
        return;
    }
    removerQuebraLinha(nomeAlvo);

    int indiceEncontrado = -1;
    for (int i = 0; i < *totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeAlvo) == 0) {
            indiceEncontrado = i;
            break;
        }
    }

    if (indiceEncontrado == -1) {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeAlvo);
        return;
    }

    for (int i = indiceEncontrado; i < *totalItens - 1; i++) {
        mochila[i] = mochila[i + 1];
    }
    (*totalItens)--;

    printf("\nItem '%s' removido com sucesso!\n", nomeAlvo);
    listarItens(mochila, *totalItens);
}

/* Realiza busca sequencial pelo nome do item e exibe seus dados */
void buscarItem(const Item mochila[], int totalItens) {
    if (totalItens == 0) {
        printf("\nA mochila esta vazia. Nenhum item para buscar.\n");
        return;
    }

    char nomeBusca[30];
    printf("\n--- Busca Sequencial por Nome ---\n");
    printf("Digite o nome do item: ");
    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) == NULL) {
        printf("Erro ao ler o nome para busca.\n");
        return;
    }
    removerQuebraLinha(nomeBusca);

    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("\nItem encontrado na posicao %d:\n", i + 1);
            printf("Nome: %s\n", mochila[i].nome);
            printf("Tipo: %s\n", mochila[i].tipo);
            printf("Quantidade: %d\n", mochila[i].quantidade);
            return;
        }
    }

    printf("\nItem '%s' nao foi encontrado na mochila.\n", nomeBusca);
}

int main(void) {
    Item mochila[MAX_ITENS];
    int totalItens = 0;
    int opcao = -1;

    do {
        printf("\n==============================\n");
        printf("   MOCHILA DA ILHA - NOVATO\n");
        printf("==============================\n");
        printf("1 - Inserir item\n");
        printf("2 - Remover item por nome\n");
        printf("3 - Listar itens\n");
        printf("4 - Buscar item por nome\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite um numero do menu.\n");
            limparBufferEntrada();
            opcao = -1;
            continue;
        }
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                inserirItem(mochila, &totalItens);
                break;
            case 2:
                removerItem(mochila, &totalItens);
                break;
            case 3:
                listarItens(mochila, totalItens);
                break;
            case 4:
                buscarItem(mochila, totalItens);
                break;
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
