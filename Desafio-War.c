#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERRITORIOS 5

// Estrutura de um território
typedef struct {
    char nome[30];
    int exercito;
} Territorio;

// Função para exibir territórios
void mostrarMapa(Territorio t[], int tam) {
    printf("\n===== MAPA ATUAL =====\n");
    for(int i = 0; i < tam; i++) {
        printf("%d) %s - Exércitos: %d\n", i + 1, t[i].nome, t[i].exercito);
    }
    printf("=======================\n");
}

// Função para realizar um ataque
void atacar(Territorio t[], int atacante, int defensor) {
    if(t[atacante].exercito <= 1) {
        printf("\n❌ O território atacante não tem exércitos suficientes para atacar!\n");
        return;
    }

    printf("\n🎯 Ataque de %s contra %s!\n", t[atacante].nome, t[defensor].nome);

    int dadoA = (rand() % 6) + 1;  // dado do atacante
    int dadoD = (rand() % 6) + 1;  // dado do defensor

    printf("Atacante tirou: %d\n", dadoA);
    printf("Defensor tirou : %d\n", dadoD);

    if(dadoA > dadoD) {
        printf("🔥 O ataque foi bem-sucedido! O defensor perde 1 exército.\n");
        t[defensor].exercito--;

        if(t[defensor].exercito <= 0) {
            printf("🏆 %s CONQUISTOU o território %s!\n", t[atacante].nome, t[defensor].nome);
            t[defensor].exercito = 1;  
        }
    } else {
        printf("🛡 O defensor resistiu! O atacante perde 1 exército.\n");
        t[atacante].exercito--;
    }
}

// Função para reforçar exércitos
void reforcar(Territorio t[], int indice) {
    printf("\n➕ %s recebeu 2 exércitos de reforço!\n", t[indice].nome);
    t[indice].exercito += 2;
}

// Função principal
int main() {
    srand(time(NULL));

    Territorio mapa[MAX_TERRITORIOS] = {
        {"Alfa", 5},
        {"Bravo", 4},
        {"Charlie", 3},
        {"Delta", 6},
        {"Echo", 2}
    };

    int opcao, a, d;

    do {
        printf("\n======= DESAFIO WAR - MENU =======\n");
        printf("1 - Mostrar mapa\n");
        printf("2 - Atacar território\n");
        printf("3 - Reforçar tropas\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                mostrarMapa(mapa, MAX_TERRITORIOS);
                break;

            case 2:
                mostrarMapa(mapa, MAX_TERRITORIOS);
                printf("Escolha território ATACANTE (1 a %d): ", MAX_TERRITORIOS);
                scanf("%d", &a);
                printf("Escolha território DEFENSOR (1 a %d): ", MAX_TERRITORIOS);
                scanf("%d", &d);

                if(a < 1 || a > MAX_TERRITORIOS || d < 1 || d > MAX_TERRITORIOS || a == d) {
                    printf("❌ Escolha inválida!\n");
                } else {
                    atacar(mapa, a - 1, d - 1);
                }
                break;

            case 3:
                mostrarMapa(mapa, MAX_TERRITORIOS);
                printf("Escolha território para reforçar: ");
                scanf("%d", &a);

                if(a < 1 || a > MAX_TERRITORIOS) {
                    printf("❌ Território inválido!\n");
                } else {
                    reforcar(mapa, a - 1);
                }
                break;

            case 0:
                printf("\nEncerrando programa...\n");
                break;

            default:
                printf("❌ Opção inválida!\n");
        }

    } while(opcao != 0);

    return 0;
}
