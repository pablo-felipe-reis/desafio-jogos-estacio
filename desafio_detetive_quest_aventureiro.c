#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NOME 50
#define MAX_PISTA 120

/* Struct que representa um comodo (no) na arvore binaria do mapa da mansao */
typedef struct Sala {
    char nome[MAX_NOME];
    char pista[MAX_PISTA];
    int pistaColetada;
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

/* Struct que representa um no na arvore binaria de busca (BST) de pistas coletadas */
typedef struct PistaNode {
    char pista[MAX_PISTA];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

/* Prototipos das funcoes */
Sala* criarSala(const char *nome, const char *pista);
PistaNode* inserirPista(PistaNode *raiz, const char *pista, int *inserida);
void exibirPistas(const PistaNode *raiz);
void explorarSalasComPistas(Sala *atual, PistaNode **arvorePistas);
void liberarArvoreSalas(Sala *raiz);
void liberarPistas(PistaNode *raiz);

static void limparRestanteLinha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta caracteres extras da linha */
    }
}

/**
 * criarSala() - cria dinamicamente um comodo com ou sem pista.
 * @param nome: Nome do comodo.
 * @param pista: Conteudo opcional da pista (pode ser NULL ou string vazia).
 * @return: Ponteiro para a nova Sala alocada dinamicamente.
 */
Sala* criarSala(const char *nome, const char *pista) {
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        printf("Erro: memoria insuficiente ao criar a sala '%s'.\n", nome);
        exit(1);
    }

    snprintf(novaSala->nome, sizeof(novaSala->nome), "%s", nome);

    if (pista != NULL && pista[0] != '\0') {
        snprintf(novaSala->pista, sizeof(novaSala->pista), "%s", pista);
    } else {
        novaSala->pista[0] = '\0';
    }

    novaSala->pistaColetada = 0;
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;

    return novaSala;
}

/**
 * inserirPista() - insere uma nova pista na arvore de busca binaria (BST) de pistas.
 * Mantem a ordem alfabetica (via strcmp) e evita duplicatas exatas.
 * @param raiz: Raiz atual da BST de pistas.
 * @param pista: Texto da pista a ser inserida.
 * @param inserida: Flag opcional (1 se inserida agora, 0 se ja existia).
 * @return: Nova raiz da BST de pistas.
 */
PistaNode* inserirPista(PistaNode *raiz, const char *pista, int *inserida) {
    if (pista == NULL || pista[0] == '\0') {
        return raiz;
    }

    if (raiz == NULL) {
        PistaNode *novoNo = (PistaNode *)malloc(sizeof(PistaNode));
        if (novoNo == NULL) {
            printf("Erro: memoria insuficiente ao armazenar a pista na BST.\n");
            exit(1);
        }

        snprintf(novoNo->pista, sizeof(novoNo->pista), "%s", pista);
        novoNo->esquerda = NULL;
        novoNo->direita = NULL;

        if (inserida != NULL) {
            *inserida = 1;
        }
        return novoNo;
    }

    int comparacao = strcmp(pista, raiz->pista);
    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista, inserida);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, pista, inserida);
    } else {
        if (inserida != NULL) {
            *inserida = 0;
        }
    }

    return raiz;
}

/**
 * exibirPistas() - imprime a arvore de pistas em ordem alfabetica (percurso em ordem / in-order).
 * @param raiz: Raiz da BST de pistas.
 */
void exibirPistas(const PistaNode *raiz) {
    if (raiz == NULL) {
        return;
    }

    exibirPistas(raiz->esquerda);
    printf("  - %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

/**
 * explorarSalasComPistas() - controla a navegacao entre salas e a coleta automatica de pistas.
 * @param atual: Sala atual onde o jogador se encontra.
 * @param arvorePistas: Ponteiro duplo para a raiz da BST de pistas coletadas.
 */
void explorarSalasComPistas(Sala *atual, PistaNode **arvorePistas) {
    char escolha;

    printf("\n=== EXPLORACAO DA MANSAO COM PISTAS (NIVEL AVENTUREIRO) ===\n");

    while (atual != NULL) {
        printf("\n--------------------------------------------------\n");
        printf("Localizacao atual: %s\n", atual->nome);

        if (atual->pista[0] != '\0') {
            if (!atual->pistaColetada) {
                int inserida = 0;
                *arvorePistas = inserirPista(*arvorePistas, atual->pista, &inserida);
                atual->pistaColetada = 1;

                printf("Pista encontrada: \"%s\"\n", atual->pista);
                if (inserida) {
                    printf("[Diario] Pista adicionada automaticamente a arvore de pistas.\n");
                }
            } else {
                printf("Pista deste comodo: \"%s\" (ja coletada anteriormente).\n", atual->pista);
            }
        } else {
            printf("Nenhuma pista encontrada neste comodo.\n");
        }

        printf("\nOpcoes disponiveis:\n");
        if (atual->esquerda != NULL) {
            printf("  (e) - Ir para a esquerda -> %s\n", atual->esquerda->nome);
        }
        if (atual->direita != NULL) {
            printf("  (d) - Ir para a direita  -> %s\n", atual->direita->nome);
        }
        printf("  (s) - Sair da exploracao e ver pistas coletadas\n");
        printf("Escolha o proximo caminho: ");

        if (scanf(" %c", &escolha) != 1) {
            limparRestanteLinha();
            printf("Entrada invalida! Use 'e', 'd' ou 's'.\n");
            continue;
        }
        limparRestanteLinha();

        escolha = (char)tolower((unsigned char)escolha);

        if (escolha == 'e') {
            if (atual->esquerda != NULL) {
                atual = atual->esquerda;
            } else {
                printf("Nao ha passagem para a esquerda a partir de %s.\n", atual->nome);
            }
        } else if (escolha == 'd') {
            if (atual->direita != NULL) {
                atual = atual->direita;
            } else {
                printf("Nao ha passagem para a direita a partir de %s.\n", atual->nome);
            }
        } else if (escolha == 's') {
            printf("\nVoce decidiu encerrar a exploracao da mansao.\n");
            return;
        } else {
            printf("Opcao invalida! Digite 'e' para esquerda, 'd' para direita ou 's' para sair.\n");
        }
    }
}

/**
 * liberarArvoreSalas() - libera recursivamente toda a memoria alocada para o mapa da mansao.
 * @param raiz: Raiz da arvore de salas.
 */
void liberarArvoreSalas(Sala *raiz) {
    if (raiz == NULL) {
        return;
    }

    liberarArvoreSalas(raiz->esquerda);
    liberarArvoreSalas(
