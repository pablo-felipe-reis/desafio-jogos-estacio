#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

/*
    Criacao da struct: definir uma struct chamada Territorio
    com os campos char nome[30], char cor[10] e int tropas.
*/
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

int JogarDados(const char* tipoJogador);
void PreencherTerritorio(int totalTerritorios, Territorio* territorios);
void ExibirPlacar(int totalTerritorios, const Territorio* territorios);
void FinalizarTerritorio(Territorio* territorios);
bool Atacar(Territorio* atacante, Territorio* defensor, int rodada);
Territorio* CriarTerritorios(int totalTerritorios);
Territorio* selecionarTerritorio(int totalTerritorios, Territorio* territorios, int id);
static void limparBuffer(void);

static void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* descarta caracteres restantes no buffer */
    }
}

int main(void) {
    int totalTerritorios = 0;
    int idAtacante = -1;
    int idDefensor = -1;

    srand((unsigned int)time(NULL));

    printf("=== WAR - NIVEL AVENTUREIRO ===\n");
    printf("QUANTOS TERRITORIOS VOCE QUER CADASTRAR? ");
    while (scanf("%d", &totalTerritorios) != 1 || totalTerritorios < 2) {
        printf("Informe um numero inteiro valido (minimo 2 territorios): ");
        limparBuffer();
    }
    limparBuffer();

    /*
        Alocacao dinamica de territorios: utilizando calloc para alocar memoria
        e inicializar todos os bytes com zero.
    */
    Territorio* territorios = CriarTerritorios(totalTerritorios);
    if (territorios == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    PreencherTerritorio(totalTerritorios, territorios);

    printf("\nParabens! Voce CONCLUIU O CADASTRO DOS TERRITORIOS.\n");
    printf("Aqui esta a LISTAGEM COMPLETA:\n\n");
    printf("%-8s %-25s %-12s %s\n", "Codigo", "Nome", "Cor", "Tropas");
    printf("--------------------------------------------------------\n");
    ExibirPlacar(totalTerritorios, territorios);

    printf("\nInforme o CODIGO do territorio atacante: ");
    while (scanf("%d", &idAtacante) != 1) {
        printf("Entrada invalida! Digite o codigo numerico do atacante: ");
        limparBuffer();
    }
    limparBuffer();

    Territorio* atacante = selecionarTerritorio(totalTerritorios, territorios, idAtacante);
    if (atacante == NULL) {
        printf("Territorio atacante invalido!\n");
        FinalizarTerritorio(territorios);
        return 1;
    }

    if (atacante->tropas <= 0) {
        printf("O territorio atacante '%s' nao possui tropas para atacar!\n", atacante->nome);
        FinalizarTerritorio(territorios);
        return 1;
    }

    printf("Informe o CODIGO do territorio defensor: ");
    while (scanf("%d", &idDefensor) != 1) {
        printf("Entrada invalida! Digite o codigo numerico do defensor: ");
        limparBuffer();
    }
    limparBuffer();

    Territorio* defensor = selecionarTerritorio(totalTerritorios, territorios, idDefensor);
    if (defensor == NULL) {
        printf("Territorio defensor invalido!\n");
        FinalizarTerritorio(territorios);
        return 1;
    }

    if (idAtacante == idDefensor) {
        printf("O territorio atacante e defensor nao podem ser o mesmo!\n");
        FinalizarTerritorio(territorios);
        return 1;
    }

    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Aviso: '%s' e '%s' possuem a mesma cor (%s)!\n",
               atacante->nome, defensor->nome, atacante->cor);
    }

    bool fimJogo = false;
    int rodada = 1;
    const int limiteRodadas = 100;

    while (!fimJogo && rodada <= limiteRodadas) {
        fimJogo = Atacar(atacante, defensor, rodada);
        rodada++;
    }

    if (!fimJogo) {
        printf("\nLimite de %d rodadas atingido sem zerar tropas.\n", limiteRodadas);
    }

    printf("\n=== RESULTADO FINAL DO JOGO ===\n");
    printf("Atacante (%s) - Tropas finais: %d\n", atacante->nome, atacante->tropas);
    printf("Defensor (%s) - Tropas finais: %d\n", defensor->nome, defensor->tropas);

    FinalizarTerritorio(territorios);
    return 0;
}

int JogarDados(const char* tipoJogador) {
    printf("Esperando o '%s' jogar os dados...\n", tipoJogador);
    sleep(1);
    return (rand() % 6) + 1;
}

bool Atacar(Territorio* atacante, Territorio* defensor, int rodada) {
    int dadoAtacante = JogarDados("JOGADOR ATACANTE");
    int dadoDefensor = JogarDados("JOGADOR DEFENSOR");

    int tropasEngajadasAtq = dadoAtacante;
    if (atacante->tropas < tropasEngajadasAtq) {
        tropasEngajadasAtq = atacante->tropas;
    }

    int tropasEngajadasDef = dadoDefensor;
    if (defensor->tropas < tropasEngajadasDef) {
        tropasEngajadasDef = defensor->tropas;
    }

    printf("\n--- %dª Rodada ---\n", rodada);
    printf("Atacante '%s' (%d tropas) rolou %d | Defensor '%s' (%d tropas) rolou %d\n",
           atacante->nome, atacante->tropas, dadoAtacante,
           defensor->nome, defensor->tropas, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        int perdaDefensor = tropasEngajadasDef;
        if (perdaDefensor > defensor->tropas) {
            perdaDefensor = defensor->tropas;
        }
        defensor->tropas -= perdaDefensor;
        atacante->tropas += perdaDefensor;

        printf("Atacante '%s' venceu a rodada e conquistou %d tropa(s)! (Atacante: %d | Defensor: %d)\n",
               atacante->nome, perdaDefensor, atacante->tropas, defensor->tropas);
    } else if (dadoDefensor > dadoAtacante) {
        int perdaAtacante = tropasEngajadasAtq;
        if (perdaAtacante > atacante->tropas) {
            perdaAtacante = atacante->tropas;
        }
        atacante->tropas -= perdaAtacante;
        defensor->tropas += perdaAtacante;

        printf("Defensor '%s' venceu a rodada e capturou %d tropa(s)! (Atacante: %d | Defensor: %d)\n",
               defensor->nome, perdaAtacante, atacante->tropas, defensor->tropas);
    } else {
        printf("Empate na rolagem de dados (%d vs %d)! Nenhuma tropa alterada.\n",
               dadoAtacante, dadoDefensor);
    }

    if (atacante->tropas <= 0 || defensor->tropas <= 0) {
        printf("Fim de Jogo!\n");
        return true;
    }

    return false;
}

void ExibirPlacar(int totalTerritorios, const Territorio* territorios) {
    for (int i = 0; i < totalTerritorios; i++) {
        printf("%-8d %-25s %-12s %d\n",
               i + 1,
               territorios[i].nome,
               territorios[i].cor,
               territorios[i].tropas);
    }
}

void PreencherTerritorio(int totalTerritorios, Territorio* territorios) {
    printf("\n=== CADASTRO DE TERRITORIOS ===\n");

    for (int i = 0; i < totalTerritorios; i++) {
        printf("\nDigite o NOME do %dº Territorio: ", i + 1);
        scanf("%29s", territorios[i].nome);
        limparBuffer();

        printf("Digite a COR do %dº Territorio: ", i + 1);
        scanf("%9s", territorios[i].cor);
        limparBuffer();

        printf("Digite as TROPAS do %dº Territorio: ", i + 1);
        while (scanf("%d", &territorios[i].tropas) != 1 || territorios[i].tropas <= 0) {
            printf("Valor invalido! Digite um numero inteiro maior que zero para as tropas: ");
            limparBuffer();
        }
        limparBuffer();
    }
}

void FinalizarTerritorio(Territorio* territorios) {
    free(territorios);
}

Territorio* selecionarTerritorio(int totalTerritorios, Territorio* territorios, int id) {
    if (id <= 0 || id > totalTerritorios) {
        printf("ID de territorio invalido!\n");
        return NULL;
    }
    return &territorios[id - 1];
}

Territorio* CriarTerritorios(int totalTerritorios) {
    if (totalTerritorios <= 0) {
        return NULL;
    }
    return (Territorio*)calloc((size_t)totalTerritorios, sizeof(Territorio));
}
