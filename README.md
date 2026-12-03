# Desafios de Jogos em C — Estácio

Repositório de estudos e aplicações práticas em **linguagem C** desenvolvido para os desafios de programação e estruturas de dados da Estácio: **Ilha**, **Tetris Stack**, **Detetive Quest** e **War**.

Cada desafio apresenta evolução gradual por níveis (**Novato**, **Aventureiro** e **Mestre**), conectando conceitos essenciais da linguagem C a estruturas de dados, ordenação, busca, árvores, tabelas hash e gerenciamento dinâmico de memória.

---

## Como Navegar e Compilar Passo a Passo

### Passo 1 — Clone ou abra o repositório
Acesse [desafio-jogos-estacio](https://github.com/pablo-felipe-reis/desafio-jogos-estacio) ou clone o projeto na sua máquina:

```bash
git clone [https://github.com/pablo-felipe-reis/desafio-jogos-estacio.git](https://github.com/pablo-felipe-reis/desafio-jogos-estacio.git)
cd desafio-jogos-estacio
```

### Passo 2 — Compile com avisos ativados
Use `gcc` com `-Wall`, `-Wextra` e `-std=c11` para identificar possíveis avisos de tipo, entradas ou variáveis logo na compilação:

```bash
gcc -Wall -Wextra -std=c11 nome_do_arquivo.c -o programa
```

### Passo 3 — Execute no terminal
Rode o binário gerado para testar o fluxo interativo do desafio:

```bash
./programa
```

> **Atenção aos nomes de arquivos no repositório:** alguns arquivos têm variação de letras maiúsculas e minúsculas (como [desafio_Ilha_Novato.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Novato.txt) e [desafio_Ilha_Aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Aventureiro.c) vs. [desafio_ilha_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_ilha_mestre.c)) e o nível mestre do Tetris Stack aparece como [desafio_TetrisStark_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStark_mestre.c) / [desafio_TetrisStark_mestre.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStark_mestre.txt). Em sistemas sensíveis a *case sensitivity* (como Linux) ou automações, respeite exatamente o nome do arquivo no comando de compilação ou padronize os nomes na raiz.

---

## Mapa Geral dos Desafios e Arquivos

| Desafio | Nível Novato | Nível Aventureiro | Nível Mestre |
| :--- | :--- | :--- | :--- |
| **Ilha** | [desafio_Ilha_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_novato.c)<br>[desafio_Ilha_Novato.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Novato.txt) | [desafio_Ilha_Aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Aventureiro.c)<br>[desafio_Ilha_Aventureiro.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Aventureiro.txt) | [desafio_ilha_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_ilha_mestre.c)<br>[desafio_ilha_mestre.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_ilha_mestre.txt) |
| **Tetris Stack** | [desafio_TetrisStack_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_novato.c)<br>[desafio_TetrisStack_novato.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_novato.txt) | [desafio_TetrisStack_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_aventureiro.c)<br>[desafio_TetrisStack_aventureiro.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_aventureiro.txt) | [desafio_TetrisStark_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStark_mestre.c)<br>[desafio_TetrisStark_mestre.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStark_mestre.txt) |
| **Detetive Quest** | [desafio_detetive_quest_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_novato.c)<br>[desafio_detetive_quest_novato.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_novato.txt) | [desafio_detetive_quest_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_aventureiro.c)<br>[desafio_detetive_quest_aventureiro.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_aventureiro.txt) | [desafio_detetive_quest_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_mestre.c)<br>[desafio_detetive_quest_mestre.txt](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_mestre.txt) |
| **War** | [war_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_novato.c) | [war_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_aventureiro.c) | [war_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_mestre.c) |

---

## 1. Desafio Ilha — Mochila, Estruturas, Ordenação e Busca

Simula o inventário de sobrevivência na ilha, evoluindo do vetor estático simples para comparações entre **vetor (lista sequencial)** e **lista encadeada**, além de ordenação, busca binária e medição de comparações.

### Passo a passo de cada nível
1. **Nível Novato ([desafio_Ilha_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_novato.c)):**
   - Define a `struct` de item (`nome`, `tipo`, `quantidade`) sobre um vetor de capacidade fixa.
   - Permite **inserir**, **remover por nome**, **listar** e **buscar** itens de forma sequencial, exibindo o estado da mochila após alterações.
2. **Nível Aventureiro ([desafio_Ilha_Aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_Ilha_Aventureiro.c)):**
   - Trabalha com `Item` e nó de lista encadeada (`No`), explorando inserção, remoção, listagem e buscas (sequencial e binária após ordenação por nome).
   - Destaca a necessidade de ordenar os elementos antes de aplicar busca binária e o uso de `strcmp` para comparar nomes.
3. **Nível Mestre ([desafio_ilha_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_ilha_mestre.c)):**
   - Reúne menus paralelos para **Vetor** (alocado dinamicamente) e **Lista Encadeada**, com inserção, remoção, listagem e busca sequencial.
   - Adiciona **ordenação por nome (Bubble Sort)** e **busca binária** no vetor, registrando o número de comparações e o tempo de execução com `clock()`, além de liberar toda a memória (`free`) ao encerrar.

```bash
gcc -Wall -Wextra -std=c11 desafio_ilha_mestre.c -o ilha_mestre && ./ilha_mestre
```

---

## 2. Desafio Tetris Stack — Fila Circular e Pilha LIFO

Modela o fluxo de peças de um jogo estilo Tetris combinando **fila circular (FIFO — *First-In, First-Out*)** e **pilha de reserva (LIFO — *Last-In, First-Out*)**.

### Passo a passo de cada nível
1. **Nível Novato ([desafio_TetrisStack_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_novato.c)):**
   - Cria peças com `nome` (`'I'`, `'O'`, `'T'`, `'L'`) e `id` inteiro único via `gerarPeca()`.
   - Mantém uma **fila circular** inicializada com 5 peças usando aritmética modular (`(indice + 1) % CAPACIDADE`), permitindo **jogar peça (`dequeue`)**, **inserir nova peça (`enqueue`)** e visualizar o estado da fila.
2. **Nível Aventureiro ([desafio_TetrisStack_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStack_aventureiro.c)):**
   - Mantém a **fila circular** de 5 peças (repondo automaticamente novas peças quando uma sai) e adiciona uma **pilha de reserva** (capacidade de 3 peças, regra LIFO).
   - Permite **jogar peça**, **reservar peça** (move da frente da fila para o topo da pilha) e **usar peça reservada** (`pop` do topo).
3. **Nível Mestre ([desafio_TetrisStark_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_TetrisStark_mestre.c)):**
   - Expande as operações sobre a fila circular e a pilha de reserva, incluindo **troca direta** entre a peça da frente da fila e o topo da pilha e **troca múltipla** entre os 3 primeiros da fila e as 3 peças da pilha, com validação de limites e exibição do estado após cada ação.

```bash
gcc -Wall -Wextra -std=c11 desafio_TetrisStack_novato.c -o tetris_novato && ./tetris_novato
```

---

## 3. Desafio Detetive Quest — Árvores, BST e Tabela Hash

Conduz a investigação de um mistério em uma mansão, evoluindo da navegação por cômodos até a organização de pistas e identificação de suspeitos.

### Passo a passo de cada nível
1. **Nível Novato ([desafio_detetive_quest_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_novato.c)):**
   - Constrói dinamicamente o mapa da mansão como uma **árvore binária** de cômodos (`Sala`), com caminhos à `esquerda` e à `direita`.
   - Permite ao jogador avançar com `'e'`, `'d'` ou encerrar com `'s'`, detectando cômodos finais (nós folha) e liberando a árvore com `liberarArvore()`.
2. **Nível Aventureiro ([desafio_detetive_quest_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_aventureiro.c)):**
   - Associa pistas opcionais aos cômodos e coleta automaticamente as pistas inéditas durante a navegação.
   - Armazena as pistas coletadas em uma **Árvore de Busca Binária (BST)** (`PistaNode`) para exibi-las em ordem alfabética ao final da exploração.
3. **Nível Mestre ([desafio_detetive_quest_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/desafio_detetive_quest_mestre.c)):**
   - Integra a **árvore binária de cômodos**, a **BST de pistas coletadas** e uma **tabela hash** (`TabelaHash`) que relaciona cada pista a um suspeito.
   - Na etapa de julgamento final, exibe as pistas em ordem alfabética, recebe a acusação do jogador e conta recursivamente quantas pistas coletadas apontam para o suspeito escolhido (exigindo ao menos 2 pistas para sustentar a acusação).

```bash
gcc -Wall -Wextra -std=c11 desafio_detetive_quest_mestre.c -o detetive_mestre && ./detetive_mestre
```

---

## 4. Desafio War — Territórios, Batalhas e Ponteiros

Simula o cadastro e a dinâmica de territórios e tropas em um jogo estratégico inspirado em *War*.

### Passo a passo de cada nível
1. **Nível Novato ([war_novato.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_novato.c)):**
   - Define a estrutura de território (`nome`, `cor`, `tropas`) em um vetor fixo de 5 territórios, lê os dados de cada um e exibe a listagem completa.
2. **Nível Aventureiro ([war_aventureiro.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_aventureiro.c)):**
   - Aloca dinamicamente os territórios com `calloc`, seleciona territórios atacante e defensor por código e simula rodadas com rolagem de dados e atualização de tropas, liberando a memória com `free` ao final.
3. **Nível Mestre ([war_mestre.c](https://github.com/pablo-felipe-reis/desafio-jogos-estacio/blob/main/war_mestre.c)):**
   - Dá continuidade às mecânicas estratégicas do jogo de territórios e regras de partida em C.

```bash
gcc -Wall -Wextra -std=c11 war_aventureiro.c -o war_aventureiro && ./war_aventureiro
```

---

## Checklist Rápido Antes de Subir Alterações

- **Compilação limpa:** testar com `gcc -Wall -Wextra -std=c11` sem erros nem avisos inesperados.
- **Memória liberada:** conferir se todo `malloc`/`calloc` possui o respectivo `free` (incluindo estruturas encadeadas e árvores).
- **Entradas seguras:** validar retornos de `scanf`/`fgets` e limpar o buffer de entrada para evitar loops ou leituras truncadas.
