#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define TAMANHO_PALAVRA 5
#define NUMERO_TENTATIVAS 6
#define TOTAL_PALAVRAS 150

char banco_de_palavras[TOTAL_PALAVRAS][TAMANHO_PALAVRA + 1] = {
    "carta", "museu", "astro", "vento", "nuvem", "trapo", "balao", "cobra", "massa", "piano",
    "lente", "limao", "navio", "pedra", "livro", "farol", "rente", "gente", "folha", "verde",
    "morar", "telha", "nobre", "plano", "surto", "bolsa", "campo", "ferro", "troca", "vazio",
    "tigre", "gosto", "risco", "cinto", "doido", "vapor", "chave", "norte", "forno", "brisa",
    "ponto", "rosto", "praia", "sinal", "couro", "cesto", "soldo", "cinza", "luzia", "curva",
    "manga", "monte", "pacto", "dente", "trevo", "puxar", "molde", "berro", "vasta", "votar",
    "turvo", "letra", "claro", "borda", "trave", "globo", "vinho", "linha", "canal", "bravo",
    "cegar", "turma", "jogar", "matar", "zebra", "grito", "roupa", "pular", "trama", "beijo",
    "lutar", "nicho", "pista", "etapa", "ganho", "sonho", "canto", "medir", "girar", "meter",
    "fundo", "horta", "passe", "troco", "carro", "livre", "junta", "rolar", "feito", "outra",
    "mudar", "seiva", "casco", "rodar", "tarde", "ficar", "algum", "certa", "fosco", "bicho",
    "briga", "festa", "dolar", "super", "gente", "vista", "prato", "frase", "deusa", "cosmo",
    "suave", "trigo", "passo", "dedos", "cerca", "livra", "grade", "jovem", "chuva", "feita",
    "rolha", "vinil", "bruto", "andar", "salto", "papel", "toldo", "ruido", "pente", "sorte",
    "barro", "cravo", "pinho", "pagar", "limpo", "tenha", "limar", "gorro", "haste", "pedal"
};

void analisar_tentativa(char palavra[], char tentativa[]) {
    int status[TAMANHO_PALAVRA] = {0}; // 0 = vermelho, 1 = amarelo, 2 = verde
    int usada[TAMANHO_PALAVRA] = {0};  // controla letras da palavra já contabilizadas

    // 1. Converte tudo para minúsculo primeiro
    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        tentativa[i] = tolower((unsigned char)tentativa[i]);
    }

    // 2. Primeiro passo: marca os VERDES (posição exata)
    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        if (tentativa[i] == palavra[i]) {
            status[i] = 2;
            usada[i] = 1;
        }
    }

    // 3. Segundo passo: marca os AMARELOS (letra existe em outra posição não usada)
    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        if (status[i] == 0) {
            for (int j = 0; j < TAMANHO_PALAVRA; j++) {
                if (!usada[j] && tentativa[i] == palavra[j]) {
                    status[i] = 1;
                    usada[j] = 1;
                    break;
                }
            }
        }
    }

    // 4. Imprime o resultado colorido
    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        if (status[i] == 2) {
            printf("\033[1;32m[ %c ]\033[0m", tentativa[i]);
        } else if (status[i] == 1) {
            printf("\033[1;33m{ %c }\033[0m", tentativa[i]);
        } else {
            printf("\033[1;31m( %c )\033[0m", tentativa[i]);
        }
    }
    printf("\n");
}

int main() {
    int opcaomenu = 0;
    srand(time(NULL)); // Inicializa o gerador aleatório apenas uma vez

    do {
        printf("\n    _       _ _       _       _                  \n");
        printf("   / \\   __| (_)_   _(_)_ __ | |__   ___    __ _ \n");
        printf("  / _ \\ / _` | \\ \\ / / | '_ \\| '_ \\ / _ \\  / _` |\n");
        printf(" / ___ \\ (_| | |\\ V /| | | | | | | |  __/ | (_| |\n");
        printf("/_/__ \\_\\__,_|_| \\_/ |_|_| |_|_| |_|\\___|  \\__,_|\n");
        printf("|  _ \\ __ _| | __ ___   ___ __ __ _| |           \n");
        printf("| |_) / _` | |/ _` \\ \\ / / '__/ _` | |           \n");
        printf("|  __/ (_| | | (_| |\\ V /| | | (_| |_|           \n");
        printf("|_|   \\__,_|_|\\__,_| \\_/ |_|  \\__,_(_)           \n\n");
        printf("=======================|Menu|=====================\n");
        printf("|               1 - Iniciar Jogo                 |\n");
        printf("|               2 - Regras                       |\n");
		printf("|               3 - Scoreboard                   |\n");
        printf("|               4 - Sair                         |\n");
        printf("==================================================\n\n");

        printf("Selecione uma opção: ");
        // Evita loop infinito se o usuário digitar uma letra no menu
        if (scanf("%d", &opcaomenu) != 1) {
            while (getchar() != '\n'); // Limpa o buffer do teclado
            printf("Opção inválida! Digite um número de 1 a 3.\n");
            continue;
        }
        while (getchar() != '\n'); // Limpa o '\n' restante

        if (opcaomenu == 1) {
			printf("\n\n==================================================\n\n");
            struct ficha_perfil {
                char user[50];
            } perfil;

            int indice, tentativas_validas = 0, acertou = 0;
            char tentativa[50];
            char palavra_sortida[TAMANHO_PALAVRA + 1];

            printf("\nDigite seu nome de usuário: ");
            fgets(perfil.user, 50, stdin);
            perfil.user[strcspn(perfil.user, "\n")] = '\0';

            indice = rand() % TOTAL_PALAVRAS;
            strcpy(palavra_sortida, banco_de_palavras[indice]);

            for (int x = 0; x < NUMERO_TENTATIVAS; x++) {
                printf("Tentativa numero %d/6: ", x + 1);
                scanf("%49s", tentativa);
                while (getchar() != '\n'); // Limpa sobras caso digite com espaço

                if (strlen(tentativa) != TAMANHO_PALAVRA) {
                    printf("A palavra deve conter exatamente 5 letras.\n");
                    x--;
                    continue;
                }

                tentativas_validas++;
                analisar_tentativa(palavra_sortida, tentativa);

                if (strcmp(palavra_sortida, tentativa) == 0) {
                    acertou = 1;
                    printf("\nParabéns, acertou!!\n");
                    printf("Nome: %s\n", perfil.user);
                    printf("Você venceu com %d tentativas\n", tentativas_validas);
                    break;
                }
            }

			if (!acertou) {
                printf("\nVocê errou, a palavra era: %s\n", palavra_sortida);
                printf("Boa sorte na próxima, %s :(\n", perfil.user);
            }

            int escolha_pos_jogo = 0;
            do {
                printf("1 - Voltar ao menu\n");
                printf("2 - Sair do jogo\n");
                printf("Escolha: ");

                if (scanf("%d", &escolha_pos_jogo) != 1) {
                    while (getchar() != '\n');
                    printf("Opção inválida! Digite 1 ou 2.\n");
                    continue;
                }
                while (getchar() != '\n');

                if (escolha_pos_jogo == 2) {
                    opcaomenu = 3;
                } else if (escolha_pos_jogo != 1) {
                    printf("Opção inválida! Digite 1 ou 2.\n");
                }
            } while (escolha_pos_jogo != 1 && escolha_pos_jogo != 2);

        } else if (opcaomenu == 2) {
			printf("\n\n==================================================\n\n");

            printf("\nRegra 1: você terá 6 rodadas para tentar acertar a palavra.\n");
            printf("Regra 2: letras verdes [ x ] significam: local correto, letra correta.\n");
            printf("Regra 3: letras amarelas { x } significam: local incorreto, a letra está na palavra.\n");
            printf("Regra 4: letras vermelhas ( x ) significam: a letra não está na palavra.\n");

			int escolha_pos_jogo = 0;
            do {
                printf("1 - Voltar ao menu\n");
                printf("2 - Sair do jogo\n");
                printf("Escolha: ");

                if (scanf("%d", &escolha_pos_jogo) != 1) {
                    while (getchar() != '\n');
                    printf("Opção inválida! Digite 1 ou 2.\n");
                    continue;
                }
                while (getchar() != '\n');

                if (escolha_pos_jogo == 2) {
                    opcaomenu = 3;
                } else if (escolha_pos_jogo != 1) {
                    printf("Opção inválida! Digite 1 ou 2.\n");
                }
            } while (escolha_pos_jogo != 1 && escolha_pos_jogo != 2);

		} else if (opcaomenu == 3) {
			printf("\n\n==================================================\n\n");

			printf("AINDA EM DESENVOLVIMENTO\n");
			int escolha_pos_jogo = 0;
            do {
                printf("1 - Voltar ao menu\n");
                printf("2 - Sair do jogo\n");
                printf("Escolha: ");

                if (scanf("%d", &escolha_pos_jogo) != 1) {
                    while (getchar() != '\n');
                    printf("Opção inválida! Digite 1 ou 2.\n");
                    continue;
                }
                while (getchar() != '\n');

                if (escolha_pos_jogo == 2) {
                    opcaomenu = 3;
                } else if (escolha_pos_jogo != 1) {
                    printf("Opção inválida! Digite 1 ou 2.\n");
                }
            } while (escolha_pos_jogo != 1 && escolha_pos_jogo != 2);

        } else if (opcaomenu != 4) {
            printf("Opção inválida!\n");
        }

    } while (opcaomenu != 4);

    return 0;
}