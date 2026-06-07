1. Ideia e Objetivo do Jogo
Qual Número Ana Pensou? é um jogo de adivinhação com personagem própria. Ana é uma personagem carismática que "pensa" em um número secreto entre 0 e 100 usando aleatoriedade. O jogador tenta descobrir o número e recebe apenas uma de duas dicas a cada tentativa: QUENTE (perto) ou FRIO (longe).
A originalidade está na combinação da personagem com um sistema de dicas propositalmente limitado: sem indicar se deve ir para cima ou para baixo, o jogador precisa raciocinar por conta própria para chegar ao número.

2. Regras e Funcionamento
2.1 Regras
    • Ana pensa em um número secreto entre 0 e 100 a cada rodada
    • O jogador digita um chute por turno
    • Ana responde apenas com QUENTE ou FRIO — sem indicar direção
    • Chutes fora do intervalo 0–100 são rejeitados com aviso da Ana
    • O jogo registra o recorde pessoal (menor número de tentativas)
    • Ana comemora de forma diferente conforme o número de tentativas usadas
    • Ao final de cada rodada, o jogador pode jogar novamente

2.2 Sistema de Dicas — Quente ou Frio
O sistema possui exatamente 2 mensagens possíveis, baseadas na distância entre o chute e o número secreto:
Distância	Dica da Ana	Significado
1 a 10 pontos	QUENTE! Você está perto!	O chute está próximo do número
Mais de 10 pontos	FRIO! Você está longe...	O chute está distante do número

Importante: Ana não diz se o número é maior ou menor — apenas quente ou frio. Isso torna o desafio mais interessante.

2.3 Reações ao Acertar
Tentativas	Reação da Ana
1 (primeira!)	"IMPOSSÍVEL! Na primeira tentativa? Você é incrível!!"
2 a 5	"Isso mesmo!! Você é muito bom nisso!"
6 a 10	"Acertou! Demorou um pouquinho, mas conseguiu!"
11 ou mais	"Ufa! Finalmente! Foram muitas tentativas..."

3. Estruturas de Programação Utilizadas
3.1 rand / srand — Ana 'pensa' no número
O gerador é inicializado com srand(time(NULL)) para garantir um número diferente a cada execução. rand() % 101 gera valores de 0 a 100:
srand((unsigned int)time(NULL));
numero_ana = rand() % 101;

3.2 FOR — Loop de Rodadas
Controla as partidas. A condição verifica se o jogador quer continuar jogando (jogar_novamente == 1):
for (jogar_novamente = 1; jogar_novamente == 1; ) {
    /* uma rodada completa com Ana */
}

3.3 WHILE — Loop de Tentativas e Validação
Dois usos do while: o loop infinito de tentativas (encerrado com break ao acertar) e a validação do menu ao fim de cada rodada:
while (1) {                         /* tentativas */
    if (chute == numero_ana) break;  /* acertou    */
}
while (jogar_novamente != 1 && jogar_novamente != 2) { /* menu */ }

3.4 IF / ELSE — Dica Quente ou Frio
Calcula a diferença absoluta entre o chute e o número secreto e decide a dica com um único if/else — exatamente 2 mensagens possíveis:
diferenca = chute - numero_ana;
if (diferenca < 0) diferenca = -diferenca;  /* valor absoluto */

if (diferenca <= 10) {
    printf("QUENTE! Voce esta perto!\n");
} else {
    printf("FRIO! Voce esta longe...\n");
}

4. Código Fonte
Código completo em C com comentários explicativos:

/*
 * ============================================================
 *  QUAL NUMERO ANA PENSOU?
 *  Disciplina: Algoritmos e Programacao - Modulo 3
 *  Autor: [Seu Nome]
 *  Data: 2026
 * ============================================================
 *
 * DESCRICAO:
 *   Ana e uma personagem misteriosa que "pensou" em um numero
 *   secreto entre 0 e 100. O jogador tenta adivinhar o numero
 *   que ela pensou. A cada tentativa, Ana da uma dica simples:
 *   QUENTE se o chute estiver perto (diferenca <= 10) ou
 *   FRIO se estiver longe (diferenca > 10).
 *
 * ESTRUTURAS UTILIZADAS:
 *   - srand / rand : Ana "pensa" em um numero aleatorio
 *   - for          : controla as rodadas do jogo
 *   - while        : loop de tentativas e validacao de entrada
 *   - if / else    : dica quente ou frio + resultado final
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    int numero_ana;       /* numero que Ana "pensou"           */
    int chute;            /* chute digitado pelo jogador       */
    int tentativas;       /* tentativas na rodada atual        */
    int diferenca;        /* distancia entre chute e numero    */
    int jogar_novamente;  /* controle do loop de rodadas       */
    int rodada = 0;       /* contador de partidas              */
    int melhor = 0;       /* recorde: menor numero tentativas  */

    /* Inicializa o gerador — Ana "pensa" diferente cada vez */
    srand((unsigned int)time(NULL));

    /* ======================================================
     *  TELA DE ABERTURA
     * ====================================================== */
    printf("\n");
    printf("  +-----------------------------------------+\n");
    printf("  |     QUAL NUMERO ANA PENSOU?             |\n");
    printf("  +-----------------------------------------+\n");
    printf("\n");
    printf("  Oi! Eu sou a Ana. :)\n");
    printf("  Pensei em um numero entre 0 e 100...\n");
    printf("  Sera que voce consegue adivinhar?\n");
    printf("  Dica: vou dizer se voce esta QUENTE ou FRIO!\n");
    printf("\n");

    /* ======================================================
     *  LOOP DE PARTIDAS  (for)
     * ====================================================== */
    for (jogar_novamente = 1; jogar_novamente == 1; ) {

        rodada++;
        tentativas = 0;

        /* Ana "pensa" em um novo numero entre 0 e 100 */
        numero_ana = rand() % 101;

        printf("  -----------------------------------------\n");
        printf("  Rodada %d — Ana ja pensou no numero!\n", rodada);
        printf("  Tente adivinhar...\n\n");

        /* ==================================================
         *  LOOP DE TENTATIVAS  (while — ate acertar)
         * ================================================== */
        while (1) {

            printf("  Seu chute: ");
            scanf("%d", &chute);
            tentativas++;

            /* Valida intervalo */
            if (chute < 0 || chute > 100) {
                printf("  Ana diz: \"Ei, so vale de 0 a 100, hein!\"\n\n");

            } else if (chute == numero_ana) {

                /* ---- ACERTOU ---- */
                if (tentativas == 1) {
                    printf("\n  Ana diz: \"IMPOSSIVEL! Na primeira tentativa?!");
                    printf(" Voce e incrivel!!\"\n");
                } else if (tentativas <= 5) {
                    printf("\n  Ana diz: \"Isso mesmo!! Voce e muito bom nisso!");
                    printf(" Acertou em %d tentativas!\"\n", tentativas);
                } else if (tentativas <= 10) {
                    printf("\n  Ana diz: \"Acertou! Demorou um pouquinho,");
                    printf(" mas conseguiu em %d tentativas!\"\n", tentativas);
                } else {
                    printf("\n  Ana diz: \"Ufa! Finalmente! Era %d mesmo.", numero_ana);
                    printf(" Foram %d tentativas...\"\n", tentativas);
                }

                /* Atualiza recorde */
                if (melhor == 0 || tentativas < melhor) {
                    melhor = tentativas;
                    printf("  Ana diz: \"Novo recorde! Seu melhor: %d tentativas!\"\n", melhor);
                } else {
                    printf("  Recorde pessoal: %d tentativas\n", melhor);
                }

                printf("\n");
                break; /* sai do while de tentativas */

            } else {

                /* ---- ERROU: apenas 2 dicas possiveis ---- */
                diferenca = chute - numero_ana;
                if (diferenca < 0) diferenca = -diferenca; /* valor absoluto */

                if (diferenca <= 10) {
                    /* Perto: distancia de 1 a 10 */
                    printf("  Ana diz: \"QUENTE! Voce esta perto!\"\n\n");
                } else {
                    /* Longe: distancia maior que 10 */
                    printf("  Ana diz: \"FRIO! Voce esta longe...\"\n\n");
                }
            }

        } /* fim do while de tentativas */

        /* Pergunta se quer jogar de novo */
        printf("  Ana diz: \"Quer tentar de novo?\"\n");
        printf("   [1] Sim, quero!\n");
        printf("   [2] Nao, obrigado\n");
        printf("  Escolha: ");

        jogar_novamente = 0;
        while (jogar_novamente != 1 && jogar_novamente != 2) {
            scanf("%d", &jogar_novamente);
            if (jogar_novamente != 1 && jogar_novamente != 2)
                printf("  Digite 1 ou 2: ");
        }
        printf("\n");

    } /* fim do for de rodadas */

    /* ======================================================
     *  TELA FINAL
     * ====================================================== */
    printf("  +-----------------------------------------+\n");
    printf("  |              FIM DE JOGO                |\n");
    printf("  +-----------------------------------------+\n");
    printf("  Partidas jogadas  : %d\n", rodada);
    printf("  Melhor resultado  : %d tentativas\n", melhor);
    printf("  +-----------------------------------------+\n");
    printf("  Ana diz: \"Foi otimo jogar com voce! Ate logo!\"\n\n");

    return 0;
}


Para compilar e executar:
gcc -o ana_pensou ana_pensou.c
./ana_pensou
