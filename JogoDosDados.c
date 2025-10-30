#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_JOGADORES 10
#define MAX_NOME 20

// Protótipos
int rolar_dado();
int rodada_jogador(const char* nome, int pontAtual);
int rodada_maquina(int pontMaq, int pontLider);
void pausar();
void animar_rolagem();

void pausar() {
    printf("\nPressione ENTER para continuar...\n");
    while (getchar() != '\n');
}

void animar_rolagem() {
    printf("Rolando dado");
    fflush(stdout); usleep(300000);
    printf("."); fflush(stdout); usleep(300000);
    printf("."); fflush(stdout); usleep(300000);
    printf(".\n");
}

int numJogadores() {
    int num;
    do {
        printf("Informe a quantidade de jogadores para o jogo (mínimo 2, sendo um a máquina): ");
        scanf("%d", &num);
        getchar();
    } while (num < 2 || num > MAX_JOGADORES);
    return num;
}

int main() {
    printf("== Bem-vindo ao 'Corrida até 100 (Multiplayer x Máquina)'! ==\n");
    printf("Regras:\n- Em cada rodada, o jogador pode rolar o dado várias vezes. Se tirar 1, perde os pontos da rodada.\n- Pode parar quando quiser e somar os pontos da rodada.\n- Vence quem atingir 100 pontos ou mais primeiro.\n");
    pausar();

    int num = numJogadores();
    char nomes[MAX_JOGADORES][MAX_NOME];
    int pontuacoes[MAX_JOGADORES] = {0};

    // Definindo nomes
    for (int i = 0; i < num - 1; i++) {
        snprintf(nomes[i], MAX_NOME, "Jogador %d", i + 1); // printf tava bugado, snprintf funcionou
    }
    snprintf(nomes[num - 1], MAX_NOME, "Máquina");

    srand(time(NULL));

    // Sorteio inicial
    int dados[MAX_JOGADORES];
    int maior = -1, empate = 0, jogadorAtual = -1;

    printf("\nSorteando quem começa...\n");

    do {
        maior = -1;
        empate = 0;

        for (int i = 0; i < num; i++) {
            pausar();
            dados[i] = rolar_dado();
            animar_rolagem();
            printf("%s rolou: %d\n", nomes[i], dados[i]);

            if (dados[i] > maior) {
                maior = dados[i];
                jogadorAtual = i;
                empate = 0;
            } else if (dados[i] == maior) {
                empate = 1;
            }
        }

        if (empate) {
            printf("\nEmpate! Todos rolam novamente!\n");
        }

    } while (empate);

    printf("\n%s começa o jogo!\n", nomes[jogadorAtual]);

    int vencedor = -1;
    int rodada = 1;

    while (vencedor == -1) {
        pausar();
        printf("\n===== Rodada %d =====\n", rodada);
        printf("Vez de %s\n", nomes[jogadorAtual]);

        int pontosRodada = 0;

        if (jogadorAtual == num - 1) {
            int lider = 0;
            for (int i = 0; i < num - 1; i++) {
                if (pontuacoes[i] > lider) lider = pontuacoes[i];
            }
            pontosRodada = rodada_maquina(pontuacoes[jogadorAtual], lider);
        } else {
            pontosRodada = rodada_jogador(nomes[jogadorAtual], pontuacoes[jogadorAtual]);
        }

        pontuacoes[jogadorAtual] += pontosRodada;

        if (pontuacoes[jogadorAtual] >= 100)
            vencedor = jogadorAtual;

        printf("\nPontuação atual:\n");
        for (int i = 0; i < num; i++) {
            printf("%s: %d pontos\n", nomes[i], pontuacoes[i]);
        }

        jogadorAtual = (jogadorAtual + 1) % num;
        rodada++;
    }

    printf("\n=== FIM DE JOGO ===\n");
    printf("Rodadas totais: %d\n", rodada - 1);
    printf("Parabéns, %s! Você venceu com %d pontos!\n", nomes[vencedor], pontuacoes[vencedor]);

    return 0;
}

int rolar_dado() {
    return (rand() % 6) + 1;
}

int rodada_jogador(const char* nome, int pontAtual) { //const char* apenas utiliza o nome (sem modificar) Ex: Jogador 1
    int total = 0;
    char escolha;

    while (1) {
        int dado = rolar_dado();
        animar_rolagem();
        printf("%s rolou %d\n", nome, dado);
        pausar();

        if (dado == 1) {
            printf("Que azar, %s! Perdeu os pontos da rodada.\n", nome);
            return 0;
        } else {
            total += dado;
            printf("%s está com %d pontos. Deseja continuar? (S/N): ", nome, pontAtual + total);
            scanf(" %c", &escolha);
            getchar();
            if (escolha == 'N' || escolha == 'n') {
                printf("%s parou. Ganhou %d pontos nesta rodada.\n", nome, total);
                return total;
            }
        }
    }
}

int rodada_maquina(int pontMaq, int pontLider) {
    int total = 0;
    int limite = 20;

    if (pontMaq + total >= 100) {
        limite = 0;
    } else if ((pontLider - pontMaq) >= 20) {
        limite = 25;
    } else if ((pontMaq - pontLider) >= 15) {
        limite = 15;
    }

    while (1) {
        int dado = rolar_dado();
        animar_rolagem();
        printf("Máquina rolou %d\n", dado);
        pausar();

        if (dado == 1) {
            printf("Azar! A máquina perdeu os pontos da rodada.\n");
            return 0;
        }

        total += dado;
        printf("Máquina acumula %d pontos na rodada (Total: %d)\n", total, pontMaq + total);
        pausar();

        if ((pontMaq + total) >= 100 || total >= limite) {
            printf("Máquina decidiu parar a rodada.\n");
            return total;
        }
    }
}