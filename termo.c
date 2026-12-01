#include <stdio.h>
#include<math.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>
#define TAMANHO_PALAVRA 5
#define NUMERO_TENTATIVAS 6

char banco_de_palavras[150][TAMANHO_PALAVRA + 1] = {"carta", "museu",
                                                    "astro", "vento", "nuvem", "trapo", "balao", "cobra", "massa", "piano", "lente", "limao",
                                                    "navio", "pedra", "livro", "farol", "rente", "gente", "folha", "verde", "morar", "telha",
                                                    "nobre", "plano", "surto", "bolsa", "campo", "ferro", "troca", "vazio", "tigre", "gosto",
                                                    "risco", "cinto", "doido", "vapor", "chave", "norte", "forno", "brisa", "ponto", "rosto",
                                                    "praia", "sinal", "couro", "cesto", "soldo", "cinza", "luzia", "curva", "manga", "monte",
                                                    "pacto", "dente", "trevo", "puxar", "molde", "berro", "vasta", "votar", "turvo", "letra",
                                                    "claro", "borda", "trave", "globo", "vinho", "linha", "canal", "bravo", "cegar", "turma",
                                                    "jogar", "matar", "zebra", "grito", "roupa", "pular", "trama", "beijo", "lutar", "nicho",
                                                    "pista", "etapa", "ganho", "sonho", "canto", "medir", "girar", "meter", "fundo", "horta",
                                                    "passe", "troco", "carro", "livre", "junta", "rolar", "feito", "outra", "mudar", "seiva",
                                                    "casco", "rodar", "tarde", "ficar", "algum", "certa", "fosco", "bicho", "briga", "festa",
                                                    "dolar", "super", "gente", "vista", "prato", "frase", "deusa", "cosmo", "suave", "trigo",
                                                    "passo", "dedos", "cerca", "livra", "grade", "jovem", "chuva", "feita", "rolha", "vinil",
                                                    "bruto", "andar", "salto", "papel", "toldo", "ruido", "pente", "sorte", "barro", "cravo",
                                                    "pinho", "pagar", "limpo", "tenha", "limar", "gorro", "haste", "pedal"
                                                   };

void analisar_tentativa(char palavra[], char tentativa[]) {
	int a, b;
	for(a = 0; a < TAMANHO_PALAVRA; a++) {
		int c = 0;
		tentativa[a] = tolower(tentativa[a]); // a letra maiúscula passa a ser minúscula
		if (palavra[a] == tentativa[a]) {
			printf("\033[1;32m[ %c ]\033[0m", tentativa[a]);
		}
		else {
			for(b = 0; b < TAMANHO_PALAVRA; b++) {
				if(palavra[b] == tentativa[a] && palavra[b] != tentativa[b]) {
					printf("\033[1;33m{ %c }\033[0m", tentativa[a]);
					c = 1;
					break;
				}
			}
			if(c == 0) {
				printf("\033[1;31m( %c )\033[0m", tentativa[a]);
			}
		}
	}
	printf("\n");
}

int main() {

	int opcaomenu;

	do {
		printf("    _       _ _       _       _                  \n");
		printf("   / \\   __| (_)_   _(_)_ __ | |__   ___    __ _ \n");
		printf("  / _ \\ / _` | \\ \\ / / | '_ \\| '_ \\ / _ \\  / _` |\n");
		printf(" / ___ \\ (_| | |\\ V /| | | | | | | |  __/ | (_| |\n");
		printf("/_/__ \\_\\__,_|_| \\_/ |_|_| |_|_| |_|\\___|  \\__,_|\n");
		printf("|  _ \\ __ _| | __ ___   ___ __ __ _| |           \n");
		printf("| |_) / _` | |/ _` \\ \\ / / '__/ _` | |           \n");
		printf("|  __/ (_| | | (_| |\\ V /| | | (_| |_|           \n");
		printf("|_|   \\__,_|_|\\__,_| \\_/ |_|  \\__,_(_)           \n");
		printf("\n");
		printf("=======================|Menu|=====================\n");
		printf("|                                                |\n");
		printf("|               1 - Iniciar Jogo                 |\n");
		printf("|               2 - Regras                       |\n");
		printf("|               3 - Sair                         |\n");
		printf("|                                                |\n");
		printf("==================================================\n\n");

		printf("Selecione uma opção: ");
		scanf("%d", &opcaomenu);
		getchar();

		if(opcaomenu == 1) {
			struct ficha_perfil {
				char user[50];
				int pontos[50];
			};

			struct ficha_perfil perfil;

			int indice, opcao, i;
			char tentativa[TAMANHO_PALAVRA + 1];
			char palavra_sortida[TAMANHO_PALAVRA + 1];

			printf("\nDigite seu nome de usuário: ");
			fgets(perfil.user, 50, stdin);
			perfil.user[strcspn(perfil.user, "\n")] = '\0';
			getchar();

            srand(time(NULL)); // srand
					indice = rand() % 150;
					strcpy(palavra_sortida, banco_de_palavras[indice]);

				for(int x = 0; x < NUMERO_TENTATIVAS; x++) {
					printf("Tentativa numero %d/6: ", x+1);
					scanf("%s", tentativa);
					i++;
					if(strlen(tentativa) != TAMANHO_PALAVRA) {
						printf("A palavra deve conter 5 letras\n");
						x--;
						continue;
					}

					analisar_tentativa(palavra_sortida, tentativa);
					if(strcmp(palavra_sortida, tentativa) == 0) {
						printf("\nParabens, acertou!!\n");
						printf("Nome: %s\n", perfil.user);
						printf("Você venceu com %d tentativas\n", i);
					}
				}
				if(strcmp(palavra_sortida, tentativa) != 0) {
					printf("Voce errou, a palavra era %s\n", palavra_sortida);
					printf("Boa sorte na próxima, %s :(\n", perfil.user);
				}
			} while(opcao != 0);
			break;
		}
		else if(opcaomenu == 2) {
			printf("\nRegra 1: você terá 6 rodadas para tentar acertar a palavra.\n");
			printf("Regra 2: letras verdes significam: local correto, letra correta.\n");
			printf("Regra 3: letras amarelas significam: local incorreto, a letra está na palavra.\n");
			printf("Regra 4: letras vermelhas significam: a palavra não está na frase.\n");
		}

	} while(opcaomenu != 3);

	return 0;
}