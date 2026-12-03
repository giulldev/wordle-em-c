/*
 * Algoritmos e Programacao II - Projeto 1: Descubra a Palavra
 * Universidade Presbiteriana Mackenzie
 *
 * Integrantes:
 *   Giullia de Abreu Carvalho
 *   Raquel da Silva Paixao
 *
 * Versao em C do Wordle: sorteia uma palavra de 5 letras de um dicionario
 * (dicionario.txt) e da ao jogador 6 tentativas para descobri-la.
 *
 * Marcacoes: '^' letra na posicao correta, '!' letra existe em outra
 *            posicao, 'x' letra nao existe na palavra.
 * Ao final, pede o nome do jogador e imprime o resumo no formato:
 *            nome; PALAVRA; tentativas; tempo_em_segundos
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ---------------------------- Constantes ------------------------------- */
#define TAM_PALAVRA     5      /* toda palavra do jogo tem 5 letras         */
#define MAX_PALAVRAS    2000   /* capacidade maxima do dicionario           */
#define MAX_TENTATIVAS  6      /* numero de chances do jogador              */
#define NOME_ARQUIVO    "dicionario.txt"

/* ============================================================================
 * Funcao: carregarDicionario
 * ----------------------------------------------------------------------
 * Le o arquivo texto "dicionario.txt" (uma palavra de 5 letras por linha)
 * e guarda cada palavra em uma matriz de caracteres (vetor de strings).
 *
 * Parametros:
 *   dicionario -> matriz onde cada linha guardara uma palavra
 *
 * Retorno:
 *   Numero de palavras efetivamente lidas do arquivo.
 *   Retorna 0 se o arquivo nao puder ser aberto.
 * ==========================================================================*/
int carregarDicionario(char dicionario[][TAM_PALAVRA + 1]) {
    FILE *arq;
    char linha[100];
    int total = 0;

    arq = fopen(NOME_ARQUIVO, "r");
    if (arq == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo \"%s\".\n", NOME_ARQUIVO);
        printf("Verifique se ele esta na mesma pasta do programa.\n");
        return 0;
    }

    /* le o arquivo linha a linha */
    while (fgets(linha, sizeof(linha), arq) != NULL && total < MAX_PALAVRAS) {
        /* remove o '\n' (e possivel '\r' do Windows) do final da linha */
        linha[strcspn(linha, "\r\n")] = '\0';

        /* so aceitamos palavras com exatamente TAM_PALAVRA letras */
        if ((int) strlen(linha) == TAM_PALAVRA) {
            strcpy(dicionario[total], linha);
            total++;
        }
    }

    fclose(arq);
    return total;
}

/* ============================================================================
 * Funcao: buscaSequencial
 * ----------------------------------------------------------------------
 * Implementacao PROPRIA de busca em vetor (sem usar bsearch/lsearch),
 * conforme pedido no enunciado. Percorre o dicionario posicao por posicao
 * comparando cada palavra com a palavra procurada.
 *
 * Parametros:
 *   dicionario -> matriz de palavras (vetor de strings)
 *   tamanho    -> quantidade de palavras validas no dicionario
 *   palavra    -> palavra que estamos procurando
 *
 * Retorno:
 *   indice (posicao) da palavra no dicionario, se encontrada;
 *   -1, caso a palavra nao exista no dicionario.
 * ==========================================================================*/
int buscaSequencial(char dicionario[][TAM_PALAVRA + 1], int tamanho, char *palavra) {
    int i;

    for (i = 0; i < tamanho; i++) {
        if (strcmp(dicionario[i], palavra) == 0) {
            return i; /* encontrou: devolve a posicao */
        }
    }
    return -1; /* percorreu tudo e nao encontrou */
}

/* ============================================================================
 * Funcao: sortearPalavra
 * ----------------------------------------------------------------------
 * Sorteia aleatoriamente uma palavra dentre as que estao no dicionario e
 * copia essa palavra para o vetor "palavraSecreta" (passado por ponteiro).
 *
 * Parametros:
 *   dicionario     -> matriz de palavras
 *   tamanho        -> quantidade de palavras no dicionario
 *   palavraSecreta -> vetor onde a palavra sorteada sera copiada (saida)
 * ==========================================================================*/
void sortearPalavra(char dicionario[][TAM_PALAVRA + 1], int tamanho, char *palavraSecreta) {
    int indiceSorteado = rand() % tamanho;
    strcpy(palavraSecreta, dicionario[indiceSorteado]);
}

/* ============================================================================
 * Funcao: paraMaiusculas
 * ----------------------------------------------------------------------
 * Converte todos os caracteres de uma string para maiusculas, para deixar
 * a exibicao do tabuleiro padronizada (ex.: "turbo" -> "TURBO").
 * ==========================================================================*/
void paraMaiusculas(char *palavra) {
    int i;
    for (i = 0; palavra[i] != '\0'; i++) {
        palavra[i] = (char) toupper((unsigned char) palavra[i]);
    }
}

/* ============================================================================
 * Funcao: paraMinusculas
 * ----------------------------------------------------------------------
 * Converte todos os caracteres de uma string para minusculas. Usada para
 * comparar a tentativa do jogador com as palavras do dicionario, que estao
 * gravadas em minusculas.
 * ==========================================================================*/
void paraMinusculas(char *palavra) {
    int i;
    for (i = 0; palavra[i] != '\0'; i++) {
        palavra[i] = (char) tolower((unsigned char) palavra[i]);
    }
}

/* ============================================================================
 * Funcao: verificarTentativa
 * ----------------------------------------------------------------------
 * Compara a tentativa do jogador com a palavra secreta e monta o vetor de
 * "marcacoes", uma marcacao por letra, seguindo a legenda dos slides:
 *   '^' -> letra na posicao correta
 *   '!' -> letra existe na palavra, mas em outra posicao
 *   'x' -> letra nao existe na palavra
 *
 * A logica e feita em duas passadas para tratar corretamente palavras
 * com letras repetidas:
 *   1a passada: marca todos os acertos exatos ('^') e "usa" essas letras
 *               da palavra secreta (para nao serem contadas de novo).
 *   2a passada: para as letras que nao acertaram a posicao, verifica se
 *               ainda sobra alguma ocorrencia disponivel na palavra
 *               secreta; se sim, marca '!', senao marca 'x'.
 *
 * Parametros:
 *   tentativa      -> palavra digitada pelo jogador (5 letras)
 *   palavraSecreta -> palavra sorteada pelo programa (5 letras)
 *   marcacoes      -> vetor de saida com TAM_PALAVRA marcacoes + '\0'
 *
 * Retorno:
 *   1 se a tentativa for igual a palavra secreta (jogador acertou), 0 caso
 *   contrario.
 * ==========================================================================*/
int verificarTentativa(char *tentativa, char *palavraSecreta, char *marcacoes) {
    int i, j;
    char letrasDisponiveis[TAM_PALAVRA + 1];

    /* copia a palavra secreta para "ir consumindo" as letras ja usadas */
    strcpy(letrasDisponiveis, palavraSecreta);

    /* inicializa todas as marcacoes como 'x' (nao esta na palavra) */
    for (i = 0; i < TAM_PALAVRA; i++) {
        marcacoes[i] = 'x';
    }
    marcacoes[TAM_PALAVRA] = '\0';

    /* 1a passada: acertos na posicao correta */
    for (i = 0; i < TAM_PALAVRA; i++) {
        if (tentativa[i] == palavraSecreta[i]) {
            marcacoes[i] = '^';
            letrasDisponiveis[i] = '*'; /* "consome" essa letra */
        }
    }

    /* 2a passada: letras certas em posicao errada */
    for (i = 0; i < TAM_PALAVRA; i++) {
        if (marcacoes[i] == '^') {
            continue; /* ja resolvido na 1a passada */
        }
        for (j = 0; j < TAM_PALAVRA; j++) {
            if (letrasDisponiveis[j] == tentativa[i]) {
                marcacoes[i] = '!';
                letrasDisponiveis[j] = '*'; /* "consome" essa ocorrencia */
                break;
            }
        }
    }

    return (strcmp(tentativa, palavraSecreta) == 0);
}

/* ============================================================================
 * Funcao: imprimirTabuleiro
 * ----------------------------------------------------------------------
 * Imprime a tentativa do jogador junto das marcacoes, no mesmo formato
 * apresentado nos slides do projeto.
 * ==========================================================================*/
void imprimirTabuleiro(char *tentativa, char *marcacoes) {
    char tentativaMaiuscula[TAM_PALAVRA + 1];
    int i;

    strcpy(tentativaMaiuscula, tentativa);
    paraMaiusculas(tentativaMaiuscula);

    printf("+-----------+\n");
    printf("| ");
    for (i = 0; i < TAM_PALAVRA; i++) {
        printf("%c ", tentativaMaiuscula[i]);
    }
    printf("|\n| ");
    for (i = 0; i < TAM_PALAVRA; i++) {
        printf("%c ", marcacoes[i]);
    }
    printf("|\n");
    printf("+-----------+\n");
}

/* ============================================================================
 * Funcao: lerTentativa
 * ----------------------------------------------------------------------
 * Le do teclado a tentativa do jogador, garantindo que a leitura funcione
 * mesmo se o usuario digitar espacos extras. Remove o '\n' final.
 *
 * Retorno:
 *   1 se conseguiu ler uma linha normalmente;
 *   0 se a entrada acabou (EOF), o que evita loop infinito nesse caso.
 * ==========================================================================*/
int lerTentativa(char *tentativa) {
    if (fgets(tentativa, TAM_PALAVRA + 2, stdin) == NULL) {
        return 0; /* entrada terminou (EOF) */
    }
    tentativa[strcspn(tentativa, "\r\n")] = '\0';

    /* limpa o restante do buffer de entrada, caso o usuario tenha
       digitado mais caracteres do que o esperado */
    if (strlen(tentativa) > TAM_PALAVRA) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descarta */
        }
    }
    return 1;
}

/* ============================================================================
 * Funcao principal
 * ==========================================================================*/
int main(void) {
    char dicionario[MAX_PALAVRAS][TAM_PALAVRA + 1];
    char palavraSecreta[TAM_PALAVRA + 1];
    char tentativa[TAM_PALAVRA + 2]; /* +2: espaco extra para detectar excesso */
    char marcacoes[TAM_PALAVRA + 1];
    char nomeJogador[100];
    int totalPalavras;
    int tentativasUsadas = 0;
    int acertou = 0;
    time_t inicio, fim;

    /* inicializa o gerador de numeros aleatorios com base no relogio */
    srand((unsigned int) time(NULL));

    /* -------- 1) Carrega o dicionario a partir do arquivo texto -------- */
    totalPalavras = carregarDicionario(dicionario);
    if (totalPalavras == 0) {
        printf("Nao foi possivel carregar palavras validas. Encerrando.\n");
        return 1;
    }

    /* -------- 2) Sorteia a palavra secreta -------- */
    sortearPalavra(dicionario, totalPalavras, palavraSecreta);

    printf("=========================================\n");
    printf("       DESCUBRA A PALAVRA (Wordle)      \n");
    printf("=========================================\n");
    printf("Descubra a palavra certa em %d tentativas.\n", MAX_TENTATIVAS);
    printf("Legenda: ^ = posicao correta | ! = letra existe, posicao errada | x = letra nao existe\n\n");

    inicio = time(NULL);

    /* -------- 3) Loop principal do jogo -------- */
    while (tentativasUsadas < MAX_TENTATIVAS && !acertou) {
        printf("Tentativa %d de %d - digite uma palavra de %d letras: ",
               tentativasUsadas + 1, MAX_TENTATIVAS, TAM_PALAVRA);
        if (!lerTentativa(tentativa)) {
            printf("\nEntrada encerrada. Encerrando o jogo.\n");
            break;
        }
        paraMinusculas(tentativa);

        /* valida o tamanho da palavra digitada */
        if ((int) strlen(tentativa) != TAM_PALAVRA) {
            printf("A palavra precisa ter exatamente %d letras. Tente novamente.\n\n", TAM_PALAVRA);
            continue; /* nao gasta tentativa */
        }

        /* valida se a palavra existe no dicionario, usando busca propria */
        if (buscaSequencial(dicionario, totalPalavras, tentativa) == -1) {
            printf("A palavra \"%s\" nao existe no dicionario. Tente outra.\n\n", tentativa);
            continue; /* nao gasta tentativa */
        }

        /* tentativa valida: conta e verifica */
        tentativasUsadas++;
        acertou = verificarTentativa(tentativa, palavraSecreta, marcacoes);
        imprimirTabuleiro(tentativa, marcacoes);
        printf("\n");
    }

    fim = time(NULL);

    /* -------- 4) Mensagem final -------- */
    if (acertou) {
        printf("Parabens! Voce acertou a palavra em %d tentativa(s)!\n", tentativasUsadas);
    } else {
        char secretaMaiuscula[TAM_PALAVRA + 1];
        strcpy(secretaMaiuscula, palavraSecreta);
        paraMaiusculas(secretaMaiuscula);
        printf("Suas tentativas acabaram. A palavra era: %s\n", secretaMaiuscula);
    }

    /* -------- 5) Pede o nome do jogador e imprime o resumo -------- */
    printf("\nDigite seu nome: ");
    if (fgets(nomeJogador, sizeof(nomeJogador), stdin) == NULL) {
        strcpy(nomeJogador, "Jogador");
    }
    nomeJogador[strcspn(nomeJogador, "\r\n")] = '\0';

    paraMaiusculas(palavraSecreta);
    printf("\nResumo da partida:\n");
    printf("%s; %s; %d; %ld\n",
           nomeJogador, palavraSecreta, tentativasUsadas, (long) (fim - inicio));

    return 0;
}
