#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOGADORES 20
#define ARQUIVO "jogadores.txt"

typedef struct {
    int id;
    char nome[50];
    int pontos;
} Jogador;

/* Limpa o buffer do teclado para evitar problemas com scanf/fgets */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Verifica se um ID ja existe no vetor (extra: impedir IDs repetidos) */
int idExiste(Jogador jogadores[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].id == id) {
            return 1;
        }
    }
    return 0;
}

/* Cadastra um novo jogador no vetor */
void cadastrarJogador(Jogador jogadores[], int *quantidade) {
    if (*quantidade >= MAX_JOGADORES) {
        printf("\nLimite de %d jogadores atingido!\n", MAX_JOGADORES);
        return;
    }

    Jogador novo;

    printf("\n--- Cadastro de Jogador ---\n");

    printf("ID: ");
    if (scanf("%d", &novo.id) != 1) {
        printf("Entrada invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    if (idExiste(jogadores, *quantidade, novo.id)) {
        printf("Ja existe um jogador com o ID %d!\n", novo.id);
        return;
    }

    printf("Nome: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0'; /* remove o \n do fgets */

    printf("Pontos: ");
    if (scanf("%d", &novo.pontos) != 1) {
        printf("Entrada invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    jogadores[*quantidade] = novo;
    (*quantidade)++;

    printf("Jogador cadastrado com sucesso!\n");
}

/* Lista todos os jogadores cadastrados */
void listarJogadores(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Jogadores ---\n");
    printf("%-5s %-30s %-8s\n", "ID", "NOME", "PONTOS");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < quantidade; i++) {
        printf("%-5d %-30s %-8d\n",
               jogadores[i].id, jogadores[i].nome, jogadores[i].pontos);
    }
}

/* Busca um jogador por ID e retorna o indice (ou -1 se nao encontrar) */
int buscarPorId(Jogador jogadores[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Ordena os jogadores por pontuacao em ordem decrescente (bubble sort) */
void ordenarPorPontuacao(Jogador jogadores[], int quantidade) {
    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = 0; j < quantidade - 1 - i; j++) {
            if (jogadores[j].pontos < jogadores[j + 1].pontos) {
                Jogador temp = jogadores[j];
                jogadores[j] = jogadores[j + 1];
                jogadores[j + 1] = temp;
            }
        }
    }
    printf("\nRanking ordenado por pontuacao (decrescente)!\n");
}

/* Exibe o jogador com a maior pontuacao */
void exibirCampeao(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado.\n");
        return;
    }

    int indiceCampeao = 0;
    for (int i = 1; i < quantidade; i++) {
        if (jogadores[i].pontos > jogadores[indiceCampeao].pontos) {
            indiceCampeao = i;
        }
    }

    printf("\n=== CAMPEAO ===\n");
    printf("ID: %d\n", jogadores[indiceCampeao].id);
    printf("Nome: %s\n", jogadores[indiceCampeao].nome);
    printf("Pontos: %d\n", jogadores[indiceCampeao].pontos);
}

/* Extra: calcula e exibe a media de pontuacao */
void exibirMedia(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado.\n");
        return;
    }

    long soma = 0;
    for (int i = 0; i < quantidade; i++) {
        soma += jogadores[i].pontos;
    }
    double media = (double) soma / quantidade;

    printf("\nMedia de pontuacao: %.2f\n", media);

    printf("Jogadores acima da media:\n");
    int encontrou = 0;
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].pontos > media) {
            printf("  - %s (%d pontos)\n", jogadores[i].nome, jogadores[i].pontos);
            encontrou = 1;
        }
    }
    if (!encontrou) {
        printf("  (nenhum)\n");
    }
}

/* Extra: salva os jogadores em arquivo .txt */
void salvarEmArquivo(Jogador jogadores[], int quantidade) {
    FILE *f = fopen(ARQUIVO, "w");
    if (f == NULL) {
        printf("\nErro ao abrir o arquivo para escrita.\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        fprintf(f, "%d;%s;%d\n",
                jogadores[i].id, jogadores[i].nome, jogadores[i].pontos);
    }

    fclose(f);
    printf("\nDados salvos em %s\n", ARQUIVO);
}

/* Extra: carrega os jogadores de arquivo .txt */
void carregarDeArquivo(Jogador jogadores[], int *quantidade) {
    FILE *f = fopen(ARQUIVO, "r");
    if (f == NULL) {
        return; /* arquivo ainda nao existe; silencioso na inicializacao */
    }

    int q = 0;
    while (q < MAX_JOGADORES &&
           fscanf(f, "%d;%49[^;];%d\n",
                  &jogadores[q].id, jogadores[q].nome, &jogadores[q].pontos) == 3) {
        q++;
    }

    *quantidade = q;
    fclose(f);
}

void exibirMenu(void) {
    printf("\n========= RANKING DE JOGADORES =========\n");
    printf("1 - Cadastrar jogador\n");
    printf("2 - Listar jogadores\n");
    printf("3 - Buscar jogador por ID\n");
    printf("4 - Ordenar ranking por pontuacao\n");
    printf("5 - Exibir campeao\n");
    printf("6 - Exibir media e jogadores acima da media\n");
    printf("7 - Salvar em arquivo\n");
    printf("0 - Sair\n");
    printf("========================================\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    Jogador jogadores[MAX_JOGADORES];
    int quantidade = 0;
    int opcao;

    carregarDeArquivo(jogadores, &quantidade);

    do {
        exibirMenu();

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida! Digite um numero.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarJogador(jogadores, &quantidade);
                break;
            case 2:
                listarJogadores(jogadores, quantidade);
                break;
            case 3: {
                int id;
                printf("\nDigite o ID a buscar: ");
                if (scanf("%d", &id) != 1) {
                    printf("Entrada invalida!\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                int indice = buscarPorId(jogadores, quantidade, id);
                if (indice == -1) {
                    printf("Jogador com ID %d nao encontrado.\n", id);
                } else {
                    printf("\nJogador encontrado:\n");
                    printf("ID: %d | Nome: %s | Pontos: %d\n",
                           jogadores[indice].id,
                           jogadores[indice].nome,
                           jogadores[indice].pontos);
                }
                break;
            }
            case 4:
                ordenarPorPontuacao(jogadores, quantidade);
                break;
            case 5:
                exibirCampeao(jogadores, quantidade);
                break;
            case 6:
                exibirMedia(jogadores, quantidade);
                break;
            case 7:
                salvarEmArquivo(jogadores, quantidade);
                break;
            case 0:
                salvarEmArquivo(jogadores, quantidade);
                printf("\nSaindo... Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
