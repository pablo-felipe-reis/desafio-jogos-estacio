# Desafios de Jogos em C — Estácio

Repositório de estudos e implementações em **linguagem C** voltado aos desafios acadêmicos de programação e estruturas de dados do curso: **Ilha**, **Tetris Stack**, **Detetive Quest** e **War**.

Cada desafio costuma ser dividido em níveis progressivos (**Novato**, **Aventureiro** e **Mestre**), permitindo praticar desde conceitos fundamentais até estruturas de dados, ordenação, busca e manipulação de memória.

---

## Como o Repositório Está Organizado

Na raiz do repositório [desafio-jogos-estacio](https://github.com/pablo-felipe-reis/desafio-jogos-estacio), os arquivos se dividem entre:
- **Códigos-fonte (`.c`):** implementações em C de cada desafio e nível.
- **Especificações/enunciados (`.txt`):** descrições de requisitos, regras e instruções de cada etapa.

### Mapa de Arquivos por Desafio

| Desafio | Nível Novato | Nível Aventureiro | Nível Mestre |
| :--- | :--- | :--- | :--- |
| **Ilha** | `desafio_Ilha_novato.c`<br>`desafio_Ilha_Novato.txt` | `desafio_Ilha_Aventureiro.c`<br>`desafio_Ilha_Aventureiro.txt` | `desafio_ilha_mestre.c`<br>`desafio_ilha_mestre.txt` |
| **Tetris Stack** | `desafio_TetrisStack_novato.c`<br>`desafio_TetrisStack_novato.txt` | `desafio_TetrisStack_aventureiro.c`<br>`desafio_TetrisStack_aventureiro.txt` | `desafio_TetrisStark_mestre.c`<br>`desafio_TetrisStark_mestre.txt` |
| **Detetive Quest** | `desafio_detetive_quest_novato.c`<br>`desafio_detetive_quest_novato.txt` | `desafio_detetive_quest_aventureiro.c`<br>`desafio_detetive_quest_aventureiro.txt` | `desafio_detetive_quest_mestre.c`<br>`desafio_detetive_quest_mestre.txt` |
| **War** | `war_novato.c` | `war_aventureiro.c` | `war_mestre.c` |

> **Observação de padronização:** alguns arquivos apresentam variações de letras maiúsculas/minúsculas (como `desafio_Ilha_Novato.txt` vs. `desafio_Ilha_novato.c`) e há o prefixo `TetrisStark` nos arquivos do nível mestre do Tetris Stack. Em sistemas sensíveis a *case sensitivity* (como Linux) ou scripts automatizados, manter nomes consistentes evita erros de caminho.

---

## Detalhamento Didático dos Desafios

### 1. Desafio Ilha (Inventário, Estruturas, Ordenação e Busca)
Simula o gerenciamento da mochila de um jogador durante a exploração de uma ilha, evoluindo da manipulação básica de vetor para comparações de estruturas de dados e eficiência de busca.

- **O que é praticado:**
  - Definição de `struct` (por exemplo, `Item` com `nome`, `tipo` e `quantidade`, e `No` para encadeamento).
  - Operações fundamentais de inventário: **inserir**, **remover**, **listar** e **buscar** itens.
  - Diferenças práticas entre **vetor (lista sequencial)** e **lista encadeada**.
  - **Ordenação** (como *Bubble Sort* ou *Selection Sort*) e **busca binária** em vetores ordenados, acompanhadas de **contador de comparações** para observar o custo de cada abordagem.
- **Arquivos:** `desafio_Ilha_novato.*`, `desafio_Ilha_Aventureiro.*` e `desafio_ilha_mestre.*`.

### 2. Desafio Tetris Stack (Fila Circular e Pilha LIFO)
Explora o controle de fluxo de peças de um jogo estilo Tetris usando duas estruturas clássicas com comportamentos complementares.

- **O que é praticado:**
  - **Fila circular (FIFO — *First-In, First-Out*):** mantém uma sequência contínua de peças futuras (ex.: capacidade de 5 peças), reaproveitando posições com aritmética modular (`(indice + 1) % TAMANHO`) e repondo novas peças conforme o jogo avança.
  - **Pilha de reserva (LIFO — *Last-In, First-Out*):** permite guardar temporariamente peças até um limite definido (ex.: 3 peças), respeitando a regra de que a última peça reservada é a primeira a sair.
  - Geração de peças com tipo e identificador único (`id`), além de validação de fila/pilha cheia ou vazia.
- **Arquivos:** `desafio_TetrisStack_novato.*`, `desafio_TetrisStack_aventureiro.*` e `desafio_TetrisStark_mestre.*`.




## Desafio Tetris Stack — Nível Novato (Guia Didático)

Neste nível do desafio, o foco é entender como funciona uma **fila circular** aplicada à sequência de peças de um jogo estilo Tetris, sem usar ainda a pilha de peças reservadas.

### O que você aprende neste desafio
- **Fila circular (FIFO — *First-In, First-Out*):** a primeira peça a entrar na fila é a primeira a sair quando jogada. Usar `(indice + 1) % CAPACIDADE_FILA` faz os índices `inicio` e `fim` darem a volta no vetor sem desperdiçar espaço nem exigir o deslocamento manual de todos os elementos a cada remoção.
- **Structs e arrays:** cada peça é agrupada em uma `struct` (`nome` do tipo `char` com `'I'`, `'O'`, `'T'` ou `'L'`, e `id` inteiro único que registra a ordem de criação).
- **Geração automática de dados:** a função `gerarPeca()` cria as peças automaticamente (inclusive no preenchimento inicial de 5 elementos), sem exigir digitação manual do jogador para cada peça.
- **Controle de fluxo e validação:** o programa impede inserir além da capacidade máxima da fila (`enqueue` quando cheia) e avisa quando não há peças para remover (`dequeue` quando vazia).

### Arquivos deste nível
- **Especificação:** `desafio_TetrisStack_novato.txt`
- **Código-fonte:** `desafio_TetrisStack_novato.c`

### Como compilar e executar
```bash
gcc -Wall -Wextra -std=c11 desafio_TetrisStack_novato.c -o desafio_TetrisStack_novato
./desafio_TetrisStack_novato
