
#include <stdio.h>

#define MAX_POLTRONAS 20
#define TARIFA 85.00

typedef struct {
    int poltrona;
    char nome[50];
    int tipo;
    float valor;
} Reserva;

float calcularValor(int tipo) {
    if (tipo == 1) {
        return TARIFA;
    } else if (tipo == 2) {
        return TARIFA / 2;
    }

    return -1;
}

int buscarPoltrona(Reserva r[], int qtd, int poltrona) {
    int i;

    for (i = 0; i < qtd; i++) {
        if (r[i].poltrona == poltrona) {
            return i;
        }
    }

    return -1;
}

int reservar(Reserva r[], int qtd) {
    int poltrona, tipo;

    if (qtd >= MAX_POLTRONAS) {
        printf("Onibus lotado.\n");
        return 0;
    }

    printf("Poltrona (1 a 20): ");
    scanf("%d", &poltrona);

    if (poltrona < 1 || poltrona > 20) {
        printf("Poltrona invalida.\n");
        return 0;
    }

    if (buscarPoltrona(r, qtd, poltrona) != -1) {
        printf("Poltrona ja reservada.\n");
        return 0; 
    }

    printf("Nome do passageiro: ");
    scanf(" %s", &r[qtd].nome);

    printf("Tipo (1 - inteira, 2 - meia): ");
    scanf("%d", &tipo);

    r[qtd].valor = calcularValor(tipo);

    if (r[qtd].valor == -1) {
        printf("Tipo invalido.\n");
        return 0;
    }

    r[qtd].poltrona = poltrona;
    r[qtd].tipo = tipo;

    printf("Reserva confirmada! Valor: R$ %.2f\n", r[qtd].valor);

    return 1;
}

void listar(Reserva r[], int qtd) {
    int i;

    if (qtd == 0) {
        printf("Nenhuma reserva cadastrada.\n");
        return;
    }

    printf("\nPoltrona | Passageiro | Tipo | Valor\n");

    for (i = 0; i < qtd; i++) {
        printf("%d | %s | %s | R$ %.2f\n",
               r[i].poltrona,
               r[i].nome,
               r[i].tipo == 1 ? "Inteira" : "Meia",
               r[i].valor);
    }
}

int cancelar(Reserva r[], int qtd, int poltrona) {
    int posicao, i;

    posicao = buscarPoltrona(r, qtd, poltrona);

    if (posicao == -1) {
        return -1;
    }

    for (i = posicao; i < qtd - 1; i++) {
        r[i] = r[i + 1];
    }

    return qtd - 1;
}

void relatorio(Reserva r[], int qtd) {
    int i;
    int inteiras = 0;
    int meias = 0;
    float total = 0;

    for (i = 0; i < qtd; i++) {
        if (r[i].tipo == 1) {
            inteiras++;
        } else {
            meias++;
        }

        total += r[i].valor;
    }

    printf("\nReservas: %d\n", qtd);
    printf("Inteiras: %d\n", inteiras);
    printf("Meias: %d\n", meias);
    printf("Poltronas livres: %d\n", MAX_POLTRONAS - qtd);
    printf("Total arrecadado: R$ %.2f\n", total);
}

int main() {
    Reserva reservas[MAX_POLTRONAS];
    int qtd = 0;
    int opcao, poltrona, resultado;

    do {
        printf("\n===== VIAGEM SEGURA =====\n");
        printf("1 - Reservar poltrona\n");
        printf("2 - Listar reservas\n");
        printf("3 - Cancelar reserva\n");
        printf("4 - Relatorio\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (reservar(reservas, qtd) == 1) {
                    qtd++;
                }
                break;

            case 2:
                listar(reservas, qtd);
                break;

            case 3:
                printf("Poltrona para cancelar: ");
                scanf("%d", &poltrona);

                resultado = cancelar(reservas, qtd, poltrona);

                if (resultado != -1) {
                    qtd = resultado;
                    printf("Reserva cancelada.\n");
                } else {
                    printf("Reserva nao encontrada.\n");
                }
                break;

            case 4:
                relatorio(reservas, qtd);
                break;

            case 0:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}

