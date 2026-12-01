#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define TAMANHO_PALAVRA 5
#define NUMERO_TENTATIVAS 6
#define ARQUIVO_PALAVRAS "palavras.txt"
#define ARQUIVO_SCOREBOARD "scoreboard.csv"

typedef struct {
    char nome[50];
    int partidas;
    int vitorias;
    int derrotas;
    int tentativas_vitorias;
    int streak;
} Jogador;

// ============================================================================
// PERSISTÊNCIA DE DADOS: BANCO DE PALAVRAS
// ============================================================================

void criar_banco_padrao(const char *caminho) {
    const char *padrao[150] = {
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

    FILE *fp = fopen(caminho, "w");
    if (!fp) {
        perror("Erro ao criar arquivo padrao de palavras");
        return;
    }

    for (int i = 0; i < 150; i++) {
        fprintf(fp, "%s\n", padrao[i]);
    }
    fclose(fp);
}

char **carregar_palavras(const char *caminho, int *total_carregadas) {
    FILE *fp = fopen(caminho, "r");
    if (!fp) {
        // Se o arquivo não existe na primeira execução, cria o padrão
        criar_banco_padrao(caminho);
        fp = fopen(caminho, "r");
        if (!fp) {
            *total_carregadas = 0;
            return NULL;
        }
    }

    int capacidade = 32;
    int count = 0;
    char **lista = malloc(capacidade * sizeof(char *));
    if (!lista) {
        fclose(fp);
        *total_carregadas = 0;
        return NULL;
    }

    char buffer[64];
    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) != TAMANHO_PALAVRA) {
            continue;
        }

        if (count >= capacidade) {
            capacidade *= 2;
            char **temp = realloc(lista, capacidade * sizeof(char *));
            if (!temp) {
                break;
            }
            lista = temp;
        }

        lista[count] = malloc((TAMANHO_PALAVRA + 1) * sizeof(char));
        if (!lista[count]) {
            break;
        }

        for (int i = 0; i < TAMANHO_PALAVRA; i++) {
            lista[count][i] = tolower((unsigned char)buffer[i]);
        }
        lista[count][TAMANHO_PALAVRA] = '\0';
        count++;
    }

    fclose(fp);
    *total_carregadas = count;
    return lista;
}

void limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void liberar_palavras(char **lista, int total) {
    if (!lista) return;
    for (int i = 0; i < total; i++) {
        free(lista[i]);
    }
    free(lista);
}

// ============================================================================
// PERSISTÊNCIA DE DADOS: SCOREBOARD (CSV)
// ============================================================================

Jogador *carregar_scoreboard(const char *caminho, int *total_jogadores) {
    FILE *fp = fopen(caminho, "r");
    if (!fp) {
        // Arquivo ainda não existe (nenhuma partida jogada)
        *total_jogadores = 0;
        return NULL;
    }

    int capacidade = 16;
    int count = 0;
    Jogador *lista = malloc(capacidade * sizeof(Jogador));
    if (!lista) {
        fclose(fp);
        *total_jogadores = 0;
        return NULL;
    }

    char linha[256];
    // Ignora cabeçalho se existir
    if (fgets(linha, sizeof(linha), fp)) {
        if (strncmp(linha, "nome;", 5) != 0) {
            rewind(fp);
        }
    }

    while (fgets(linha, sizeof(linha), fp)) {
        linha[strcspn(linha, "\r\n")] = '\0';
        if (strlen(linha) == 0) continue;

        Jogador j;
        if (sscanf(linha, "%49[^;];%d;%d;%d;%d;%d",
                   j.nome, &j.partidas, &j.vitorias,
                   &j.derrotas, &j.tentativas_vitorias, &j.streak) == 6) {
            if (count >= capacidade) {
                capacidade *= 2;
                Jogador *temp = realloc(lista, capacidade * sizeof(Jogador));
                if (!temp) break;
                lista = temp;
            }
            lista[count++] = j;
        }
    }

    fclose(fp);
    *total_jogadores = count;
    return lista;
}

int salvar_scoreboard(const char *caminho, const Jogador *lista, int total) {
    FILE *fp = fopen(caminho, "w");
    if (!fp) {
        perror("Erro ao salvar scoreboard");
        return 0;
    }

    fprintf(fp, "nome;partidas;vitorias;derrotas;tentativas_vitorias;streak\n");
    for (int i = 0; i < total; i++) {
        fprintf(fp, "%s;%d;%d;%d;%d;%d\n",
                lista[i].nome,
                lista[i].partidas,
                lista[i].vitorias,
                lista[i].derrotas,
                lista[i].tentativas_vitorias,
                lista[i].streak);
    }

    fclose(fp);
    return 1;
}

void registrar_partida(const char *nome_jogador, int venceu, int tentativas) {
    int total = 0;
    Jogador *lista = carregar_scoreboard(ARQUIVO_SCOREBOARD, &total);

    int idx = -1;
    for (int i = 0; i < total; i++) {
        if (strcasecmp(lista[i].nome, nome_jogador) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        Jogador *temp = realloc(lista, (total + 1) * sizeof(Jogador));
        if (!temp) {
            free(lista);
            printf("Erro de memoria ao atualizar scoreboard.\n");
            return;
        }
        lista = temp;
        idx = total;
        total++;

        strncpy(lista[idx].nome, nome_jogador, sizeof(lista[idx].nome) - 1);
        lista[idx].nome[sizeof(lista[idx].nome) - 1] = '\0';
        lista[idx].partidas = 0;
        lista[idx].vitorias = 0;
        lista[idx].derrotas = 0;
        lista[idx].tentativas_vitorias = 0;
        lista[idx].streak = 0;
    }

    lista[idx].partidas++;
    if (venceu) {
        lista[idx].vitorias++;
        lista[idx].tentativas_vitorias += tentativas;
        lista[idx].streak++;
    } else {
        lista[idx].derrotas++;
        lista[idx].streak = 0;
    }

    if (salvar_scoreboard(ARQUIVO_SCOREBOARD, lista, total)) {
        printf("\n[Progresso salvo em %s | Sequencia atual: %d]\n",
               ARQUIVO_SCOREBOARD, lista[idx].streak);
    }

    free(lista);
}

int comparar_jogadores(const void *a, const void *b) {
    const Jogador *ja = (const Jogador *)a;
    const Jogador *jb = (const Jogador *)b;

    if (jb->vitorias != ja->vitorias) {
        return jb->vitorias - ja->vitorias;
    }
    double media_a = ja->vitorias > 0 ? (double)ja->tentativas_vitorias / ja->vitorias : 99.0;
    double media_b = jb->vitorias > 0 ? (double)jb->tentativas_vitorias / jb->vitorias : 99.0;
    if (media_a < media_b) return -1;
    if (media_a > media_b) return 1;
    return 0;
}

void exibir_scoreboard(void) {
    int total = 0;
    Jogador *lista = carregar_scoreboard(ARQUIVO_SCOREBOARD, &total);

    printf("\n====================| SCOREBOARD |====================\n");
    if (!lista || total == 0) {
        printf("Nenhum registro encontrado. Jogue uma partida primeiro!\n");
        printf("======================================================\n");
        free(lista);
        return;
    }

    qsort(lista, total, sizeof(Jogador), comparar_jogadores);

    printf("%-4s %-18s %-8s %-8s %-8s %-7s\n",
           "Pos", "Jogador", "Part.", "Vit.", "Media", "Sequencia");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        double media = lista[i].vitorias > 0
                           ? (double)lista[i].tentativas_vitorias / lista[i].vitorias
                           : 0.0;
        printf("#%-3d %-18.18s %-8d %-8d %-8.2f %-7d\n",
               i + 1,
               lista[i].nome,
               lista[i].partidas,
               lista[i].vitorias,
               media,
               lista[i].streak);
    }
    printf("======================================================\n");

    free(lista);
}

// ============================================================================
// LÓGICA DO JOGO E INTERFACE
// ============================================================================

void analisar_tentativa(const char palavra[], char tentativa[]) {
    int status[TAMANHO_PALAVRA] = {0}; // 0 = vermelho, 1 = amarelo, 2 = verde
    int usada[TAMANHO_PALAVRA] = {0};

    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        tentativa[i] = tolower((unsigned char)tentativa[i]);
    }

    for (int i = 0; i < TAMANHO_PALAVRA; i++) {
        if (tentativa[i] == palavra[i]) {
            status[i] = 2;
            usada[i] = 1;
        }
    }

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

int menu_pos_tela(void) {
    int escolha = 0;
    do {
        printf("\n1 - Voltar ao menu\n");
        printf("2 - Sair do jogo\n");
        printf("Escolha: ");

        if (scanf("%d", &escolha) != 1) {
            while (getchar() != '\n');
            printf("Opcao invalida! Digite 1 ou 2.\n");
            continue;
        }
        while (getchar() != '\n');

        if (escolha == 2) {
            return 4; // Encerra o loop principal
        } else if (escolha != 1) {
            printf("Opcao invalida! Digite 1 ou 2.\n");
        }
    } while (escolha != 1 && escolha != 2);

    return 0;
}

int main(void) {
    int opcaomenu = 0;
    int total_palavras = 0;

    srand((unsigned int)time(NULL));

    char **banco_de_palavras = carregar_palavras(ARQUIVO_PALAVRAS, &total_palavras);
    if (!banco_de_palavras || total_palavras == 0) {
        fprintf(stderr, "Erro critico: nao foi possivel carregar o banco de palavras.\n");
        return 1;
    }

    do {
        limpar_tela();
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

        printf("Selecione uma opcao: ");
        if (scanf("%d", &opcaomenu) != 1) {
            while (getchar() != '\n');
            printf("Opcao invalida! Digite um numero de 1 a 4.\n");
            continue;
        }
        while (getchar() != '\n');

        if (opcaomenu == 1) {
            limpar_tela();
            printf("\n==================================================\n");
            char nome_usuario[50];
            int indice, tentativas_validas = 0, acertou = 0;
            char tentativa[50];
            char palavra_sortida[TAMANHO_PALAVRA + 1];

            printf("\nDigite seu nome de usuario: ");
            if (fgets(nome_usuario, sizeof(nome_usuario), stdin)) {
                nome_usuario[strcspn(nome_usuario, "\r\n")] = '\0';
            }

            for (int i = 0; nome_usuario[i] != '\0'; i++) {
                if (nome_usuario[i] == ';') nome_usuario[i] = '_';
            }
            if (strlen(nome_usuario) == 0) {
                strcpy(nome_usuario, "Anonimo");
            }

            indice = rand() % total_palavras;
            strcpy(palavra_sortida, banco_de_palavras[indice]);

            for (int x = 0; x < NUMERO_TENTATIVAS; x++) {
                printf("Tentativa numero %d/6: ", x + 1);
                scanf("%49s", tentativa);
                while (getchar() != '\n');

                if (strlen(tentativa) != TAMANHO_PALAVRA) {
                    printf("A palavra deve conter exatamente 5 letras.\n");
                    x--;
                    continue;
                }

                tentativas_validas++;
                analisar_tentativa(palavra_sortida, tentativa);

                if (strcmp(palavra_sortida, tentativa) == 0) {
                    acertou = 1;
                    printf("\nParabens, acertou!!\n");
                    printf("Nome: %s\n", nome_usuario);
                    printf("Voce venceu com %d tentativas\n", tentativas_validas);
                    break;
                }
            }

            if (!acertou) {
                printf("\nVoce errou, a palavra era: %s\n", palavra_sortida);
                printf("Boa sorte na proxima, %s :(\n", nome_usuario);
            }

            // Persiste o resultado da partida no scoreboard.csv
            registrar_partida(nome_usuario, acertou, tentativas_validas);

            if (menu_pos_tela() == 4) {
                opcaomenu = 4;
            }

        } else if (opcaomenu == 2) {
            limpar_tela();
            printf("\n==================================================\n");
            printf("\nRegra 1: voce tera 6 rodadas para tentar acertar a palavra.\n");
            printf("Regra 2: letras verdes [ x ] significam: local correto, letra correta.\n");
            printf("Regra 3: letras amarelas { x } significam: local incorreto, a letra esta na palavra.\n");
            printf("Regra 4: letras vermelhas ( x ) significam: a letra nao esta na palavra.\n");

            if (menu_pos_tela() == 4) {
                opcaomenu = 4;
            }

        } else if (opcaomenu == 3) {
            limpar_tela();
            exibir_scoreboard();

            if (menu_pos_tela() == 4) {
                opcaomenu = 4;
            }

        } else if (opcaomenu != 4) {
            printf("Opcao invalida!\n");
        }

    } while (opcaomenu != 4);

    liberar_palavras(banco_de_palavras, total_palavras);
    return 0;
}