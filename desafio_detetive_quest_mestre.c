#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAM_HASH 31
#define MAX_NOME 60
#define MAX_PISTA 120
#define MAX_SUSPEITO 50

/* No da arvore binaria que representa um comodo da mansao */
typedef struct Sala {
    char nome[MAX_NOME];
    int pistaColetada;
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

/* No da arvore de busca binaria (BST) para armazenar pistas coletadas em ordem */
typedef struct PistaNode {
    char pista[MAX_PISTA];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

/* Entrada encadeada da tabela hash associando pista -> suspeito */
typedef struct HashEntry {
    char pista[MAX_PISTA];
    char suspeito[MAX_SUSPEITO];
    struct HashEntry *proximo;
} HashEntry;

/* Tabela hash com encadeamento externo */
typedef struct {
    HashEntry *baldes[TAM_HASH];
} TabelaHash;

/* Prototipos das funcoes obrigatorias e auxiliares */
Sala* criarSala(const char *nome);
const char* obterPistaDaSala(const char *nomeSala);
PistaNode* inserirPista(PistaNode *raiz, const char *pista, int *inserida);
PistaNode* adicionarPista(PistaNode *raiz, const char *pista, int *inserida);
void exibirPistasEmOrdem(const PistaNode *raiz);
void liberarPistas(PistaNode *raiz);

unsigned int funcaoHash(const char *chave);
void inicializarHash(TabelaHash *tabela);
void inserirNaHash(TabelaHash *tabela, const char *pista, const char *suspeito);
const char* encontrarSuspeito(const TabelaHash *tabela, const char *pista);
void liberarHash(TabelaHash *tabela);

int contarPistasSuspeitoRec(const PistaNode *raiz, const TabelaHash *tabela, const char *suspeitoAcusado);
void explorarSalas(Sala *atual, PistaNode **arvorePistas, const TabelaHash *tabela);
void verificarSuspeitoFinal(const PistaNode *arvorePistas, const TabelaHash *tabela);
void liberarArvoreSalas(Sala *raiz);

static void limparRestanteLinha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta caracteres extras da linha */
    }
}

static void lerLinha(char *destino, size_t tamanho) {
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

/*
 * criarSala() – cria dinamicamente um comodo.
 */
Sala* criarSala(const char *nome) {
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        printf("Erro: memoria insuficiente ao criar comodo '%s'.\n", nome);
        exit(1);
    }

    snprintf(novaSala->nome, sizeof(novaSala->nome), "%s", nome);
    novaSala->pistaColetada = 0;
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

/* Retorna uma pista estatica associada ao nome exclusivo do comodo, ou NULL se nao houver */
const char* obterPistaDaSala(const char *nomeSala) {
    if (strcmp(nomeSala, "Hall de Entrada") == 0) {
        return "Luva de couro com inicial bordada";
    }
    if (strcmp(nomeSala, "Biblioteca") == 0) {
        return "Pagina rasgada de livro de quimica";
    }
    if (strcmp(nomeSala, "Sala de Estar") == 0) {
        return "Taca de vinho com residuo amargo";
    }
    if (strcmp(nomeSala, "Cozinha") == 0) {
        return "Chave mestra escondida no saleiro";
    }
    if (strcmp(nomeSala, "Escritorio") == 0) {
        return "Bilhete ameaca com caligrafia inclinada";
    }
    if (strcmp(nomeSala, "Adega") == 0) {
        return "Pegada de bota enlameada proximo ao barril";
    }
    return NULL;
}

/*
 * inserirPista() / adicionarPista() – insere a pista coletada na arvore de pistas (BST).
 */
PistaNode* inserirPista(PistaNode *raiz, const char *pista, int *inserida) {
    if (pista == NULL || pista[0] == '\0') {
        return raiz;
    }

    if (raiz == NULL) {
        PistaNode *novo = (PistaNode *)malloc(sizeof(PistaNode));
        if (novo == NULL) {
            printf("Erro: memoria insuficiente ao inserir pista na BST.\n");
            exit(1);
        }
        snprintf(novo->pista, sizeof(novo->pista), "%s", pista);
        novo->esquerda = NULL;
        novo->direita = NULL;
        if (inserida != NULL) {
            *inserida = 1;
        }
        return novo;
    }

    int cmp = strcmp(pista, raiz->pista);
    if (cmp < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista, inserida);
    } else if (cmp > 0) {
        raiz->direita = inserirPista(raiz->direita, pista, inserida);
    } else {
        if (inserida != NULL) {
            *inserida = 0;
        }
    }

    return raiz;
}

/* Alias modular para adicionarPista() conforme especificacao */
PistaNode* adicionarPista(PistaNode *raiz, const char *pista, int *inserida) {
    return inserirPista(raiz, pista, inserida);
}

/* Exibe todas as pistas coletadas em ordem alfabetica (percurso em ordem da BST) */
void exibirPistasEmOrdem(const PistaNode *raiz) {
    if (raiz == NULL) {
        return;
    }
    exibirPistasEmOrdem(raiz->esquerda);
    printf("  - %s\n", raiz->pista);
    exibirPistasEmOrdem(raiz->direita);
}

void liberarPistas(PistaNode *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberarPistas(raiz->esquerda);
    liberarPistas(raiz->direita);
    free(raiz);
}

/* Funcao hash djb2 para distribuir chaves de texto (pistas) */
unsigned int funcaoHash(const char *chave) {
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char)*chave++) != '\0') {
        hash = ((hash << 5) + hash) + (unsigned long)c;
    }
    return (unsigned int)(hash % TAM_HASH);
}

void inicializarHash(TabelaHash *tabela) {
    for (int i = 0; i < TAM_HASH; i++) {
        tabela->baldes[i] = NULL;
    }
}

/*
 * inserirNaHash() – insere associacao pista/suspeito na tabela hash.
 */
void inserirNaHash(TabelaHash *tabela, const char *pista, const char *suspeito) {
    unsigned int indice = funcaoHash(pista);
    HashEntry *atual = tabela->baldes[indice];

    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            snprintf(atual->suspeito, sizeof(atual->suspeito), "%s", suspeito);
            return;
        }
        atual = atual->proximo;
    }

    HashEntry *novaEntrada = (HashEntry *)malloc(sizeof(HashEntry));
    if (novaEntrada == NULL) {
        printf("Erro: memoria insuficiente na tabela hash.\n");
        exit(1);
    }

    snprintf(novaEntrada->pista, sizeof(novaEntrada->pista), "%s", pista);
    snprintf(novaEntrada->suspeito, sizeof(novaEntrada->suspeito), "%s", suspeito);
    novaEntrada->proximo = tabela->baldes[indice];
    tabela->baldes[indice] = novaEntrada;
}

/*
 * encontrarSuspeito() – consulta o suspeito correspondente a uma pista.
 */
const char* encontrarSuspeito(const TabelaHash *tabela, const char *pista) {
    unsigned int indice = funcaoHash(pista);
    const HashEntry *atual = tabela->baldes[indice];

    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0) {
            return atual->suspeito;
        }
        atual = atual->proximo;
