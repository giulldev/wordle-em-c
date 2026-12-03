# Descubra a Palavra — Wordle em C

Jogo de adivinhação de palavras no terminal, inspirado no Wordle, escrito em C. O programa sorteia uma palavra de 5 letras a partir de um dicionário em arquivo texto, e o jogador tem 6 tentativas pra descobri-la, recebendo uma dica por letra a cada palpite.

## Sobre

Projeto 1 da disciplina de **Algoritmos e Programação II** (Turma 02A), na Universidade Presbiteriana Mackenzie (2º semestre de 2026), desenvolvido em dupla.

Ao final da partida (acertando ou não), o programa pede o nome do jogador e imprime uma linha de resumo no formato:

```
nome; PALAVRA; tentativas; tempo_em_segundos
```

## Como funciona

Cada palpite recebe uma marcação por letra:

| Símbolo | Significado |
|:---:|---|
| `^` | A letra existe e está na **posição correta** |
| `!` | A letra existe na palavra, mas está em **outra posição** |
| `x` | A letra **não existe** na palavra |

A parte mais interessante é a verificação de palavras com **letras repetidas**, feita em duas passadas:

1. **1ª passada:** marca todos os acertos exatos (`^`) e "consome" essas letras da palavra secreta, pra que não sejam contadas de novo.
2. **2ª passada:** pras letras restantes, procura uma ocorrência ainda disponível na palavra secreta. Se encontra, marca `!` e consome essa ocorrência. Se não, marca `x`.

Assim, se a palavra secreta tem um só `R` e o palpite tem dois, apenas um deles é marcado como presente.

Outras regras do jogo:

- Palpites com tamanho diferente de 5 letras são recusados **sem gastar tentativa**.
- Palpites que não existem no dicionário também são recusados sem gastar tentativa. Essa checagem usa uma **busca sequencial implementada do zero** (sem `bsearch` nem `lsearch`).
- Maiúsculas e minúsculas são tratadas da mesma forma: o palpite é convertido pra minúsculas antes de comparar.
- Se a entrada de dados acabar (EOF), o programa encerra sem ficar preso em loop.

## O dicionário

O jogo lê as palavras do arquivo `dicionario.txt`, que precisa estar **na mesma pasta do programa**, no formato:

- uma palavra por linha;
- exatamente 5 letras, em minúsculas e sem acentos;
- até 2000 palavras (linhas com outro tamanho são ignoradas).

Este repositório inclui um `dicionario.txt` pequeno, de exemplo, só pra você poder testar o jogo. Pra jogar com mais variedade, é só trocar por uma lista maior no mesmo formato.

## Como compilar e executar

Requer um compilador C (por exemplo, `gcc`).

```bash
gcc -Wall -Wextra -o adivinha_palavras adivinha_palavras.c
./adivinha_palavras
```

## Exemplo de partida

Neste exemplo a palavra secreta era `CORPO`. Repare nos dois primeiros avisos de entrada inválida (que não gastam tentativa) e em como o `R` repetido de `CARRO` é tratado:

```
=========================================
       DESCUBRA A PALAVRA (Wordle)      
=========================================
Descubra a palavra certa em 6 tentativas.
Legenda: ^ = posicao correta | ! = letra existe, posicao errada | x = letra nao existe

Tentativa 1 de 6 - digite uma palavra de 5 letras: abc
A palavra precisa ter exatamente 5 letras. Tente novamente.

Tentativa 1 de 6 - digite uma palavra de 5 letras: xxxxx
A palavra "xxxxx" nao existe no dicionario. Tente outra.

Tentativa 1 de 6 - digite uma palavra de 5 letras: carro
+-----------+
| C A R R O |
| ^ x ^ x ^ |
+-----------+

Tentativa 2 de 6 - digite uma palavra de 5 letras: tempo
+-----------+
| T E M P O |
| x x x ^ ^ |
+-----------+

Tentativa 3 de 6 - digite uma palavra de 5 letras: corpo
+-----------+
| C O R P O |
| ^ ^ ^ ^ ^ |
+-----------+

Parabens! Voce acertou a palavra em 3 tentativa(s)!

Digite seu nome: Ana

Resumo da partida:
Ana; CORPO; 3; 0
```

## Estrutura do projeto

```
.
├── adivinha_palavras.c   # código-fonte completo
├── dicionario.txt        # dicionário de exemplo (uma palavra de 5 letras por linha)
└── README.md
```

Principais funções:

- `carregarDicionario()` — lê o arquivo e guarda as palavras válidas numa matriz de caracteres;
- `buscaSequencial()` — busca própria pra validar se o palpite existe no dicionário;
- `sortearPalavra()` — escolhe a palavra secreta com `rand()`;
- `verificarTentativa()` — gera as marcações `^`, `!` e `x` (lógica de duas passadas);
- `imprimirTabuleiro()` — desenha o palpite e suas marcações;
- `lerTentativa()` — leitura segura da entrada, descartando o excesso de caracteres.

## O que eu pratiquei neste projeto

- Manipulação de strings e vetores de strings em C;
- Leitura de arquivos texto e tratamento de erro quando o arquivo não existe;
- Implementação de um algoritmo de busca do zero;
- Lógica para tratar letras repetidas corretamente, em duas passadas;
- Validação de entrada e proteção contra loop infinito em caso de EOF;
- Organização do código em funções pequenas, com cada uma documentada.

## Autoras

- **Giullia de Abreu Carvalho** — [GitHub](https://github.com/SEU-USUARIO)
- **Raquel da Silva Paixão** — [GitHub](https://github.com/USUARIO-DA-RAQUEL)
