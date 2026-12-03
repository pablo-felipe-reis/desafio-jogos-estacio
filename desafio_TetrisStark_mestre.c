#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define CAPACIDADE_PILHA 3
#define QTD_TROCA_MULTIPLA 3

/* Representa uma peca do jogo com tipo ('I', 'O', 'T', 'L') e identificador unico */
typedef struct {
    char nome;
    int id;
} Peca;

/* Fila circular de tamanho fixo para as proximas pecas */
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
    const char tipos[] = {'I', 'O', 'T', 'L'};
    const int totalTipos = (int)(sizeof(tipos) / sizeof(tipos[0]));

    Peca nova;
    nova.nome = tipos[rand() % totalTipos];
    nova.id = (*proximoId)++;
    return nova;
}

void inicializarFila(FilaCircular *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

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

int quantidadeNaPilha(const PilhaReserva *pilha) {
    return pilha->topo + 1;
}

/* Insere uma peca no final da fila circular (enqueue) */
int enfileirar(FilaCircular *fila, Peca peca) {
    if (filaEstaCheia(fila)) {
        return 0;
    }
    fila->itens[fila->fim] = peca;
    fila->fim = (fila->fim + 1) % TAMANHO_FILA;
    fila->quantidade++;
    return 1;
}

/* Remove e retorna a peca da frente da fila circular (dequeue) */
int desenfileirar(FilaCircular *fila, Peca *removida) {
    if (filaEstaVazia(fila)) {
        return 0;
    }
    *removida = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % TAMANHO_FILA;
    fila->quantidade--;
    return 1;
}

/* Empilha uma peca no topo da pilha de reserva (push) */
int empilhar(PilhaReserva *pilha, Peca peca) {
    if (pilhaEstaCheia(pilha)) {
        return 0;
    }
    pilha->topo++;
    pilha->itens[pilha->topo] = peca;
    return 1;
}

/* Desempilha e retorna a peca do topo da pilha de reserva (pop) */
int desempilhar(PilhaReserva *pilha, Peca *removida) {
    if (pilhaEstaVazia(pilha)) {
        return 0;
    }
    *removida = pilha->itens[pilha->topo];
    pilha->topo--;
    return 1;
}

/* Preenche a fila inicialmente ate atingir TAMANHO_FILA */
void preencherFilaInicial(FilaCircular *fila, int *proximoId) {
    while (!filaEstaCheia(fila)) {
        Peca peca = gerarPeca(proximoId);
        enfileirar(fila, peca);
    }
}

/* Gera e insere uma nova peca no final da fila para mante-la cheia quando possivel */
void reporFilaSeNecessario(FilaCircular *fila, int *proximoId) {
    if (!filaEstaCheia(fila)) {
        Peca nova = gerarPeca(proximoId);
        enfileirar(fila, nova);
    }
}

/* Opcao 4: troca a peca da frente da fila com a peca do topo da pilha */
int trocarPecaAtual(FilaCircular *fila, PilhaReserva *pilha) {
    if (filaEstaVazia(fila) || pilhaEstaVazia(pilha)) {
        return 0;
    }

    int idxFrenteFila = fila->inicio;
    int idxTopoPilha = pilha->topo;

    Peca temp = fila->itens[idxFrenteFila];
    fila->itens[idxFrenteFila] = pilha->itens[idxTopoPilha];
    pilha->itens[idxTopoPilha] = temp;
    return 1;
}

/* Opcao 5: alterna os 3 primeiros da fila com as 3 pecas da pilha */
int trocaMultipla(FilaCircular *fila, PilhaReserva *pilha) {
    if (fila->quantidade < QTD_TROCA_MULTIPLA || quantidadeNaPilha(pilha) < QTD_TROCA_MULTIPLA) {
        return 0;
    }

    for (int i = 0; i < QTD_TROCA_MULTIPLA; i++) {
        int idxFila = (fila->inicio + i) % TAMANHO_FILA;
        int idxPilha = pilha->topo - i;

        Peca temp = fila->itens[idxFila];
        fila->itens[idxFila] = pilha->itens[idxPilha];
        pilha->itens[idxPilha] = temp;
    }
    return 1;
}

/* Exibe o estado atual da fila de pecas e da pilha de reserva */
void exibirEstado(const FilaCircular *fila, const PilhaReserva *pilha) {
    printf("\n------------------------------------------------------------\n");
    printf("Estado atual:\n");

    printf("Fila de pecas\t\t");
    if (filaEstaVazia(fila)) {
        printf("[Vazia]");
    } else {
        for (int i = 0; i < fila->quantidade; i++) {
            int idx = (fila->inicio + i) % TAMANHO_FILA;
            printf("[%c %d] ", fila->itens[idx].nome, fila->itens[idx].id);
        }
    }
    printf("\n");

    printf("Pilha de reserva\t(Topo -> base): ");
    if (pilhaEstaVazia(pilha)) {
        printf("[Vazia]");
    } else {
        for (int i = pilha->topo; i >= 0; i--) {
            printf("[%c %d] ", pilha->itens[i].nome, pilha->itens[i].id);
        }
    }
    printf("\n------------------------------------------------------------\n");
}

void exibirMenu(void) {
    printf("\nOpcoes disponiveis:\n");
    printf("Codigo\tAcao\n");
    printf("1\tJogar peca da frente da fila\n");
    printf("2\tEnviar peca da fila para a pilha de reserva\n");
    printf("3\tUsar peca da pilha de reserva\n");
    printf("4\tTrocar peca da frente da fila com o topo da pilha\n");
    printf("5\tTrocar os 3 primeiros da fila com as 3 pecas da pilha\n");
    printf("0\tSair\n");
    printf("Opcao escolhida: ");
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
    inicial
