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
 *   que ela pensou. A cada tentativa, Ana da uma dica com sua
 *   propria personalidade: ela fica animada quando o jogador
 *   chega perto, e da dicas com emocao quando erra muito.
 *
 * ESTRUTURAS UTILIZADAS:
 *   - srand / rand : Ana "pensa" em um numero aleatorio
 *   - for          : controla as rodadas do jogo
 *   - while        : loop de tentativas e validacao de entrada
 *   - if / else if : reacoes da Ana conforme o chute do jogador
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    int numero_ana;       /* numero que Ana "pensou"           */
    int chute;            /* chute digitado pelo jogador       */
    int tentativas;       /* tentativas na rodada atual        */
    int diferenca;        /* distancia entre chute e resposta  */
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
    printf("  Vou te dar dicas a cada tentativa!\n");
    printf("\n");

    /* ======================================================
     *  LOOP DE PARTIDAS  (for)
     * ====================================================== */
    for (jogar_novamente = 1; jogar_novamente == 1; ) {

        rodada++;
        tentativas = 0;

        /* Ana "pensa" em um novo numero */
        numero_ana = rand() % 101;   /* 0 a 100 */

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

                /* ---- ERROU: calcula distancia para dar dica com emocao ---- */
                diferenca = chute - numero_ana;
                if (diferenca < 0) diferenca = -diferenca; /* valor absoluto */

                if (chute < numero_ana) {

                    /* Chute abaixo do numero */
                    if (diferenca > 40) {
                        printf("  Ana diz: \"Haha, muito baixo! Estou pensando");
                        printf(" em algo BEM maior que %d!\"\n\n", chute);
                    } else if (diferenca > 15) {
                        printf("  Ana diz: \"Ainda baixo... tente um numero");
                        printf(" maior que %d.\"\n\n", chute);
                    } else if (diferenca > 5) {
                        printf("  Ana diz: \"Quase! Um pouquinho acima de %d...\"\n\n", chute);
                    } else {
                        printf("  Ana diz: \"Esquentou! So um pouquinho mais!\"\n\n");
                    }

                } else {

                    /* Chute acima do numero */
                    if (diferenca > 40) {
                        printf("  Ana diz: \"Haha, muito alto! Estou pensando");
                        printf(" em algo BEM menor que %d!\"\n\n", chute);
                    } else if (diferenca > 15) {
                        printf("  Ana diz: \"Ainda alto... tente um numero");
                        printf(" menor que %d.\"\n\n", chute);
                    } else if (diferenca > 5) {
                        printf("  Ana diz: \"Quase! Um pouquinho abaixo de %d...\"\n\n", chute);
                    } else {
                        printf("  Ana diz: \"Esquentou! So um pouquinho menos!\"\n\n");
                    }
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
