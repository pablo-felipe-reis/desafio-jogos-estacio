#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAPACIDADE_FILA 5

/* Representa uma peca do jogo com seu tipo ('I', 'O', 'T', 'L') e ID unico */
typedef struct {
    char nome;
    int id;
} Peca;

/* Estrutura de fila circular com tamanho fixo */
typedef struct {
    Peca itens[CAPACIDADE_FILA];
    int inicio;     /* indice do primeiro elemento (frente da fila) */
    int fim;        /* indice onde o proximo elemento sera inserido */
    int quantidade; /* quantidade atual de pecas na fila */
} FilaPecas;

/* Gera automaticamente uma nova peca com tipo aleatorio e ID sequencial unico */
Peca gerarPeca(int *proximoId) {
    const char tipos[] = {'I', 'O', 'T', 'L'};
    const int totalTipos = (int)(sizeof(tipos) / sizeof(tipos[0]));

    Peca nova;
    nova.nome = tipos[rand() % totalTipos];
    nova.id = (*proximoId)++;
    return nova;
}

/* Inicializa a fila circular vazia */
void inicializarFila(FilaPecas *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

int filaEstaVazia(const FilaPecas *fila) {
    return fila->quantidade == 0;
}

int filaEstaCheia(const FilaPecas *fila) {
    return fila->quantidade == CAPACIDADE_FILA;
}

/* Insere uma nova peca no final da fila circular (enqueue) */
int enfileirarPeca(FilaPecas *fila, Peca peca) {
    if (filaEstaCheia(fila)) {
        return 0;
    }

    fila->itens[fila->fim] = peca;
    fila->fim = (fila->fim + 1) % CAPACIDADE_FILA;
    fila->quantidade++;
    return 1;
}

/* Remove a peca da frente da fila circular (dequeue) */
int desenfileirarPeca(FilaPecas *fila, Peca *pecaRemovida) {
    if (filaEstaVazia(fila)) {
        return 0;
    }

    *pecaRemovida = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % CAPACIDADE_FILA;
    fila->quantidade--;
    return 1;
}

/* Exibe o estado atual da fila mostrando tipo (nome) e id de cada peca */
void exibirFila(const FilaPecas *fila) {
    printf("\nFila de pecas: ");

    if (filaEstaVazia(fila)) {
        printf("[Vazia]\n");
        return;
    }

    for (int i = 0; i < fila->quantidade; i++) {
        int indiceReal = (fila->inicio + i) % CAPACIDADE_FILA;
        printf("[%c %d] ", fila->itens[indiceReal].nome, fila->itens[indiceReal].id);
    }
    printf("\n");
}

/* Limpa caracteres pendentes no buffer do teclado apos scanf */
static void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta entrada restante */
    }
}

/* Preenche a fila inicialmente com CAPACIDADE_FILA pecas */
void preencherFilaInicial(FilaPecas *fila, int *proximoId) {
    while (!filaEstaCheia(fila)) {
        Peca peca = gerarPeca(proximoId);
        enfileirarPeca(fila, peca);
    }
}

int main(void) {
    FilaPecas fila;
    int proximoId = 0;
    int opcao = -1;

    srand((unsigned int)time(NULL));

    inicializarFila(&fila);
    preencherFilaInicial(&fila, &proximoId);

    printf("=== TETRIS STACK - NIVEL NOVATO ===\n");
    exibirFila(&fila);

    do {
        printf("\nOpcoes de acao:\n");
        printf("1 - Jogar peca (dequeue)\n");
        printf("2 - Inserir nova peca (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite um numero inteiro.\n");
            limparBuffer();
            opcao = -1;
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: {
                Peca jogada;
                if (desenfileirarPeca(&fila, &jogada)) {
                    printf("\nPeca jogada: [%c %d]\n", jogada.nome, jogada.id);
                } else {
                    printf("\nA fila esta vazia! Nao ha peca para jogar.\n");
                }
                exibirFila(&fila);
                break;
            }
            case 2: {
                if (filaEstaCheia(&fila)) {
                    printf("\nA fila esta cheia (capacidade maxima: %d)! Jogue uma peca antes de inserir outra.\n",
                           CAPACIDADE_FILA);
                } else {
                    Peca novaPeca = gerarPeca(&proximoId);
                    enfileirarPeca(&fila, novaPeca);
                    printf("\nNova peca inserida no final da fila: [%c %d]\n", novaPeca.nome, novaPeca.id);
                }
                exibirFila(&fila);
                break;
            }
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Escolha 1, 2 ou 0.\n");
                exibirFila(&fila);
                break;
        }
    } while (opcao != 0);

    return 0;
}
