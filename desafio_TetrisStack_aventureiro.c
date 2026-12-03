#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define CAPACIDADE_PILHA 3

/* Representa uma peca do jogo com tipo ('I', 'O', 'T', 'L') e identificador unico */
typedef struct {
    char nome;
    int id;
} Peca;

/* Fila circular com tamanho fixo de elementos */
typedef struct {
    Peca itens[TAMANHO_FILA];
    int inicio;
    int fim;
    int quantidade;
} FilaCircular;

/* Pilha linear LIFO para pecas reservadas */
typedef struct {
    Peca itens[CAPACIDADE_PILHA];
    int topo;
} PilhaReserva;

/* Gera automaticamente uma nova peca com tipo aleatorio e ID sequencial unico */
Peca gerarPeca(int *proximoId) {
    const char tiposDisponiveis[] = {'I', 'O', 'T', 'L'};
    const int totalTipos = (int)(sizeof(tiposDisponiveis) / sizeof(tiposDisponiveis[0]));

    Peca novaPeca;
    novaPeca.nome = tiposDisponiveis[rand() % totalTipos];
    novaPeca.id = (*proximoId)++;
    return novaPeca;
}

/* Inicializa a fila circular vazia */
void inicializarFila(FilaCircular *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

/* Inicializa a pilha de reserva vazia */
void inicializarPilha(PilhaReserva *pilha) {
    pilha->topo = -1;
}

int filaEstaVazia(const FilaCircular *fila) {
    return fila->quantidade == 0;
}

int filaEstaCheia(const FilaCircular *fila) {
    return fila->quantidade == TAMANHO_FILA;
}

int pilhaEstaVazia(const PilhaReserva *pilha) {
    return pilha->topo < 0;
}

int pilhaEstaCheia(const PilhaReserva *pilha) {
    return pilha->topo >= CAPACIDADE_PILHA - 1;
}

/* Insere uma peca no final da fila circular */
int enfileirar(FilaCircular *fila, Peca peca) {
    if (filaEstaCheia(fila)) {
        return 0;
    }
    fila->itens[fila->fim] = peca;
    fila->fim = (fila->fim + 1) % TAMANHO_FILA;
    fila->quantidade++;
    return 1;
}

/* Remove e retorna a peca da frente da fila circular */
int desenfileirar(FilaCircular *fila, Peca *pecaRemovida) {
    if (filaEstaVazia(fila)) {
        return 0;
    }
    *pecaRemovida = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % TAMANHO_FILA;
    fila->quantidade--;
    return 1;
}

/* Empilha uma peca no topo da pilha de reserva */
int empilhar(PilhaReserva *pilha, Peca peca) {
    if (pilhaEstaCheia(pilha)) {
        return 0;
    }
    pilha->topo++;
    pilha->itens[pilha->topo] = peca;
    return 1;
}

/* Desempilha e retorna a peca do topo da pilha de reserva */
int desempilhar(PilhaReserva *pilha, Peca *pecaRemovida) {
    if (pilhaEstaVazia(pilha)) {
        return 0;
    }
    *pecaRemovida = pilha->itens[pilha->topo];
    pilha->topo--;
    return 1;
}

/* Preenche a fila inicialmente com TAMANHO_FILA pecas */
void preencherFilaInicial(FilaCircular *fila, int *proximoId) {
    while (!filaEstaCheia(fila)) {
        Peca peca = gerarPeca(proximoId);
        enfileirar(fila, peca);
    }
}

/* Garante que a fila permaneca cheia apos uma remocao ou reserva */
void reporFila(FilaCircular *fila, int *proximoId) {
    if (!filaEstaCheia(fila)) {
        Peca novaPeca = gerarPeca(proximoId);
        enfileirar(fila, novaPeca);
    }
}

/* Exibe o estado atual da fila circular e da pilha de reserva (Topo -> Base) */
void exibirEstado(const FilaCircular *fila, const PilhaReserva *pilha) {
    printf("\n======================================================\n");
    printf("Estado atual:\n");

    printf("Fila de pecas\t\t");
    if (filaEstaVazia(fila)) {
        printf("[Vazia]");
    } else {
        for (int i = 0; i < fila->quantidade; i++) {
            int indice = (fila->inicio + i) % TAMANHO_FILA;
            printf("[%c %d] ", fila->itens[indice].nome, fila->itens[indice].id);
        }
    }
    printf("\n");

    printf("Pilha de reserva\t(Topo -> Base): ");
    if (pilhaEstaVazia(pilha)) {
        printf("[Vazia]");
    } else {
        for (int i = pilha->topo; i >= 0; i--) {
            printf("[%c %d] ", pilha->itens[i].nome, pilha->itens[i].id);
        }
    }
    printf("\n======================================================\n");
}

void exibirMenu(void) {
    printf("\nOpcoes de Acao:\n");
    printf("Codigo\tAcao\n");
    printf("1\tJogar peca\n");
    printf("2\tReservar peca\n");
    printf("3\tUsar peca reservada\n");
    printf("0\tSair\n");
    printf("Escolha uma opcao: ");
}

static void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta entrada restante */
    }
}

int main(void) {
    FilaCircular fila;
    PilhaReserva pilha;
    int proximoId = 0;
    int opcao = -1;

    srand((unsigned int)time(NULL));

    inicializarFila(&fila);
    inicializarPilha(&pilha);
    preencherFilaInicial(&fila, &proximoId);

    do {
        exibirEstado(&fila, &pilha);
        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            printf("\nEntrada invalida! Digite um numero valido.\n");
            limparBuffer();
            opcao = -1;
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: {
                Peca jogada;
                if (desenfileirar(&fila, &jogada)) {
                    printf("\nPeca jogada: [%c %d] (removida do jogo).\n", jogada.nome, jogada.id);
                    reporFila(&fila, &proximoId);
