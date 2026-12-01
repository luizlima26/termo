# Termo (Adivinha Palavra) em C

Implementação em linha de comando (CLI) do jogo de adivinhação de palavras **Termo** desenvolvida em linguagem C para o **3º Miniprojeto (MP03 — Projeto Livre com Persistência de Dados em C)** da disciplina de Introdução à Programação (UFG)

## Integrantes do Grupo
* Luiz Henrique Lima de Oliveira

---

## Proposta e Funcionalidades

O objetivo do projeto é recriar a mecânica clássica de descoberta de palavras de 5 letras em até 6 tentativas, integrando armazenamento persistente de dados em arquivos externos e alocação dinâmica de memória.

* **Jogabilidade no Terminal:** Validação de tamanho da palavra, tratamento de letras repetidas e feedback visual com cores ANSI (`[ x ]` verde para posição correta, `{ x }` amarelo para letra existente em outra posição e `( x )` vermelho para letra ausente)
* **Banco de Palavras Externo (`palavras.txt`):** Carregamento dinâmico de palavras a partir de um arquivo texto externo, permitindo editar ou expandir o vocabulário sem recompilar o programa. Caso o arquivo não exista na primeira execução, uma base padrão com 150 palavras é criada automaticamente
* **Scoreboard Persistente (`scoreboard.csv`):** Registro automático do desempenho de cada jogador (partidas jogadas, vitórias, derrotas, média de tentativas e sequência atual de vitórias / *streak*), exibido em um ranking ordenado.
* **Interface Limpa e Multiplataforma:** Limpeza automática de tela entre menus e suporte à compilação tanto no Windows quanto no Linux.

---

## Tecnologias e Conceitos Utilizados

* **Linguagem C (padrão C99/C11)** e compilador **GCC**
* **Manipulação de Arquivos:** `fopen`, `fclose`, `fgets`, `fprintf`, `sscanf` e `rewind`
* **Estruturas de Dados (`struct`):** Modelagem do perfil e estatísticas de cada jogador (`Jogador`)
* **Ponteiros e Alocação Dinâmica:** Uso de `malloc`, `realloc` e `free` para gerenciar listas de palavras e registros de jogadores de tamanho variável na memória
* **Ordenação (`qsort`):** Classificação do ranking por número de vitórias e menor média de tentativas

---
## Estrutura dos Dados (`struct Jogador`)

As estatísticas de cada perfil carregado na memória e salvo em `scoreboard.csv` são organizadas na seguinte estrutura:

| Campo | Tipo | Descrição |
|---|---|---|
| `nome` | `char[50]` | Nome de identificação do jogador |
| `partidas` | `int` | Total de partidas jogadas |
| `vitorias` | `int` | Total de partidas vencidas |
| `derrotas` | `int` | Total de partidas perdidas |
| `tentativas_vitorias` | `int` | Soma das tentativas usadas apenas nas vitórias (usada para calcular a média) |
| `streak` | `int` | Sequência atual de vitórias consecutivas (zerada em caso de derrota) |

## Como Funciona a Persistência de Dados

Toda a persistência é implementada nativamente em C utilizando dois arquivos na mesma pasta do executável:

1. **`palavras.txt` (Leitura e Inicialização):**
   * Ao iniciar, `carregar_palavras()` abre o arquivo em modo leitura (`"r"`) e aloca dinamicamente um vetor de strings (`char **`) conforme a quantidade de palavras válidas encontradas.
   * Se o arquivo ainda não existir, `criar_banco_padrao()` gera o arquivo automaticamente para evitar falhas de execução.

2. **`scoreboard.csv` (Leitura, Atualização e Escrita):**
   * Ao final de cada partida, `registrar_partida()` carrega os registros existentes via `carregar_scoreboard()` para um vetor dinâmico de `Jogador *`.
   * Se o nome do jogador já estiver cadastrado, suas estatísticas são atualizadas; caso contrário, o vetor é expandido com `realloc` para incluir o novo perfil.
   * Em seguida, `salvar_scoreboard()` regrava os dados atualizados no arquivo `.csv` delimitado por ponto e vírgula (`nome;partidas;vitorias;derrotas;tentativas_vitorias;streak`) e libera a memória com `free`.

---

## Principais Funções do Código (`termo.c`)

* `carregar_palavras()` / `criar_banco_padrao()` / `liberar_palavras()`: Gerenciam a leitura do `palavras.txt`, a criação do arquivo padrão caso ausente e a liberação da memória alocada.
* `carregar_scoreboard()` / `salvar_scoreboard()`: Realizam a leitura e a escrita estruturada dos perfis no arquivo `scoreboard.csv`.
* `registrar_partida()`: Atualiza ou insere o histórico do jogador após cada partida e persiste as alterações em disco.
* `exibir_scoreboard()` / `comparar_jogadores()`: Carregam os registros, ordenam o ranking com `qsort` e exibem a tabela formatada no terminal.
* `analisar_tentativa()`: Compara o palpite com a palavra sorteada em duas passagens (verdes e amarelos) e imprime o resultado colorido no terminal.
* `limpar_tela()` / `menu_pos_tela()`: Controlam a limpeza do terminal e a navegação entre partidas, regras, ranking e saída.

---

## Estrutura do Repositório

```text
termo/
├── termo.c            # Código-fonte principal do jogo e módulo de persistência
├── palavras.txt       # Banco de palavras de 5 letras (gerado/lido pelo programa)
├── scoreboard.csv     # Histórico de jogadores e pontuações (gerado após a 1ª partida)
└── README.md          # Documentação do projeto
