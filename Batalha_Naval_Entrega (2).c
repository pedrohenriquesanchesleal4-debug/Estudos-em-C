#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LINHAS 10
#define COLUNAS 10
#define QTD_NAVIOS 5
#define VAZIO 0
#define NAVIO 1
#define AGUA 2
#define ACERTO 3
#define HORIZONTAL 0
#define VERTICAL 1
#define MAX_TENTATIVAS 1000
#define AFUNDOU 4
#define TIRO_INVALIDO -1
#define MAX_PARTIDAS 1000
#define DESISTENCIA 0
#define VITORIA 1
#define EM_ANDAMENTO -1
#define JOGADA_DESISTENCIA -1

struct Partida {
    int rodada, resultado, qtdTiros;
};

struct Navio {
    int tamanho, acertos;
    int linha, coluna, orientacao;
};

void menuInicial(void) {
    printf("Escolha uma opcao\n");
    printf("1 - Novo jogo\n");
    printf("2 - Historico\n");
    printf("3 - Sair\n");
}

void limparTabuleiros(
    int tabuleiroNavios[LINHAS][COLUNAS],
    int tabuleiroJogadas[LINHAS][COLUNAS]
) {
    int linha, coluna;

    for (linha = 0; linha < LINHAS; linha++) {
        for (coluna = 0; coluna < COLUNAS; coluna++) {
            tabuleiroNavios[linha][coluna] = VAZIO;
            tabuleiroJogadas[linha][coluna] = VAZIO;
        }
    }
}

int validarLimitesNavio(int linha, int coluna, int comprimento, int orientacao) {
    int ultimaLinha = linha;
    int ultimaColuna = coluna;

    if (linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS ||
        comprimento <= 0) {
        return 0;
    }

    if (orientacao == HORIZONTAL) {
        if (comprimento > COLUNAS) {
            return 0;
        }
        ultimaColuna = coluna + comprimento - 1;
    } else if (orientacao == VERTICAL) {
        if (comprimento > LINHAS) {
            return 0;
        }
        ultimaLinha = linha + comprimento - 1;
    } else {
        return 0;
    }

    return ultimaLinha >= 0 && ultimaLinha < LINHAS &&
           ultimaColuna >= 0 && ultimaColuna < COLUNAS;
}

int posicionarNavio(int matriz[LINHAS][COLUNAS], int linha, int coluna,
                    int comprimento, int orientacao) {
    int deslocamento, passoLinha, passoColuna;

    if (!validarLimitesNavio(linha, coluna, comprimento, orientacao)) {
        return 0;
    }

    passoLinha = (orientacao == VERTICAL);
    passoColuna = (orientacao == HORIZONTAL);

    for (deslocamento = 0; deslocamento < comprimento; deslocamento++) {
        if (matriz[linha + deslocamento * passoLinha]
                  [coluna + deslocamento * passoColuna] != VAZIO) {
            return 0;
        }
    }

    for (deslocamento = 0; deslocamento < comprimento; deslocamento++) {
        matriz[linha + deslocamento * passoLinha]
              [coluna + deslocamento * passoColuna] = NAVIO;
    }

    return 1;
}

int posicionarNavioHorizontal(int matriz[LINHAS][COLUNAS], int linha,
                              int coluna, int comprimento) {
    return posicionarNavio(matriz, linha, coluna, comprimento, HORIZONTAL);
}

int posicionarNavioVertical(int matriz[LINHAS][COLUNAS], int linha,
                            int coluna, int comprimento) {
    return posicionarNavio(matriz, linha, coluna, comprimento, VERTICAL);
}

int sortearValor(int limite) {
    return rand() % limite;
}

int gerarFrota(int tabuleiroNavios[LINHAS][COLUNAS],
               int tabuleiroJogadas[LINHAS][COLUNAS],
               struct Navio frota[QTD_NAVIOS], int limiteTentativas) {
    const int tamanhos[QTD_NAVIOS] = {4, 3, 3, 2, 2};
    int i, tentativa, colocou, linha, coluna, orientacao, sucesso;

    limparTabuleiros(tabuleiroNavios, tabuleiroJogadas);

    for (i = 0; i < QTD_NAVIOS; i++) {
        frota[i].tamanho = 0;
        frota[i].acertos = 0;
        frota[i].linha = 0;
        frota[i].coluna = 0;
        frota[i].orientacao = HORIZONTAL;
    }

    if (limiteTentativas <= 0) {
        return 0;
    }

    for (i = 0; i < QTD_NAVIOS; i++) {
        colocou = 0;

        for (tentativa = 0; tentativa < limiteTentativas; tentativa++) {
            linha = sortearValor(LINHAS);
            coluna = sortearValor(COLUNAS);
            orientacao = sortearValor(2);

            if (orientacao == HORIZONTAL) {
                sucesso = posicionarNavioHorizontal(
                    tabuleiroNavios, linha, coluna, tamanhos[i]
                );
            } else {
                sucesso = posicionarNavioVertical(
                    tabuleiroNavios, linha, coluna, tamanhos[i]
                );
            }

            if (sucesso) {
                frota[i].tamanho = tamanhos[i];
                frota[i].acertos = 0;
                frota[i].linha = linha;
                frota[i].coluna = coluna;
                frota[i].orientacao = orientacao;
                colocou = 1;
                break;
            }
        }

        if (!colocou) {
            limparTabuleiros(tabuleiroNavios, tabuleiroJogadas);
            for (i = 0; i < QTD_NAVIOS; i++) {
                frota[i].tamanho = 0;
                frota[i].acertos = 0;
                frota[i].linha = 0;
                frota[i].coluna = 0;
                frota[i].orientacao = HORIZONTAL;
            }
            return 0;
        }
    }

    return 1;
}

long long lerInteiro(void) {
    int caractere;
    int negativo = 0;
    int temDigito = 0;
    int invalido = 0;
    long long numero = 0;

    do {
        caractere = getchar();
        if (caractere == EOF) {
            return -2147483649LL;
        }
    } while (caractere == ' ' || caractere == '\t' ||
             caractere == '\n' || caractere == '\r');

    if (caractere == '-' || caractere == '+') {
        negativo = (caractere == '-');
        caractere = getchar();
    }

    while (caractere != EOF && caractere != ' ' && caractere != '\t' &&
           caractere != '\n' && caractere != '\r') {
        if (caractere >= '0' && caractere <= '9') {
            temDigito = 1;
            if (numero <= 2147483648LL) {
                numero = numero * 10 + (caractere - '0');
            }
            if (numero > 2147483648LL) {
                invalido = 1;
            }
        } else {
            invalido = 1;
        }
        caractere = getchar();
    }

    if (!temDigito || invalido ||
        (!negativo && numero > 2147483647LL) ||
        (negativo && numero > 2147483648LL)) {
        return 2147483649LL;
    }

    return negativo ? -numero : numero;
}

void mostrarTabuleiroJogadas(int matriz[LINHAS][COLUNAS]) {
    int linha, coluna;

    printf("\n   ");
    for (coluna = 0; coluna < COLUNAS; coluna++) {
        printf("%2d ", coluna + 1);
    }
    printf("\n");

    for (linha = 0; linha < LINHAS; linha++) {
        printf("%2d ", linha + 1);
        for (coluna = 0; coluna < COLUNAS; coluna++) {
            if (matriz[linha][coluna] == ACERTO) {
                printf(" X ");
            } else if (matriz[linha][coluna] == AGUA) {
                printf(" O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void mostrarTabuleiroCompleto(
    int tabuleiroNavios[LINHAS][COLUNAS],
    int tabuleiroJogadas[LINHAS][COLUNAS]
) {
    int linha, coluna;

    printf("\nTabuleiro final:\n");
    printf("   ");
    for (coluna = 0; coluna < COLUNAS; coluna++) {
        printf("%2d ", coluna + 1);
    }
    printf("\n");

    for (linha = 0; linha < LINHAS; linha++) {
        printf("%2d ", linha + 1);
        for (coluna = 0; coluna < COLUNAS; coluna++) {
            if (tabuleiroNavios[linha][coluna] == ACERTO) {
                printf(" X ");
            } else if (tabuleiroNavios[linha][coluna] == NAVIO) {
                printf(" N ");
            } else if (tabuleiroJogadas[linha][coluna] == AGUA) {
                printf(" O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
    printf("Legenda: N = navio intacto, X = parte atingida, O = agua.\n");
}

int encontrarNavio(struct Navio frota[QTD_NAVIOS], int linha, int coluna) {
    int i, deslocamento, linhaNavio, colunaNavio;

    for (i = 0; i < QTD_NAVIOS; i++) {
        for (deslocamento = 0; deslocamento < frota[i].tamanho; deslocamento++) {
            linhaNavio = frota[i].linha;
            colunaNavio = frota[i].coluna;

            if (frota[i].orientacao == VERTICAL) {
                linhaNavio += deslocamento;
            } else {
                colunaNavio += deslocamento;
            }

            if (linhaNavio == linha && colunaNavio == coluna) {
                return i;
            }
        }
    }

    return -1;
}

int contarNaviosRestantes(struct Navio frota[QTD_NAVIOS]) {
    int i, restantes = 0;

    for (i = 0; i < QTD_NAVIOS; i++) {
        if (frota[i].acertos < frota[i].tamanho) {
            restantes++;
        }
    }

    return restantes;
}

int todosNaviosAfundados(struct Navio frota[QTD_NAVIOS]) {
    return contarNaviosRestantes(frota) == 0;
}

int verificarFimDePartida(struct Navio frota[QTD_NAVIOS], int desistiu) {
    if (todosNaviosAfundados(frota)) {
        return VITORIA;
    }
    if (desistiu) {
        return DESISTENCIA;
    }
    return EM_ANDAMENTO;
}

int realizarTiro(
    int tabuleiroNavios[LINHAS][COLUNAS],
    int tabuleiroJogadas[LINHAS][COLUNAS],
    struct Navio frota[QTD_NAVIOS],
    int linha,
    int coluna
) {
    int indiceNavio;

    if (linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS ||
        tabuleiroJogadas[linha][coluna] != VAZIO) {
        return TIRO_INVALIDO;
    }

    if (tabuleiroNavios[linha][coluna] != NAVIO) {
        tabuleiroJogadas[linha][coluna] = AGUA;
        return AGUA;
    }

    indiceNavio = encontrarNavio(frota, linha, coluna);
    if (indiceNavio < 0) {
        return TIRO_INVALIDO;
    }

    tabuleiroNavios[linha][coluna] = ACERTO;
    tabuleiroJogadas[linha][coluna] = ACERTO;
    frota[indiceNavio].acertos++;

    if (frota[indiceNavio].acertos == frota[indiceNavio].tamanho) {
        return AFUNDOU;
    }

    return ACERTO;
}

void exibirHistorico(const struct Partida historico[], int qtdPartidas) {
    int i;

    printf("\n=== Historico de partidas ===\n");

    if (qtdPartidas <= 0) {
        printf("Nenhuma partida registrada\n\n");
        return;
    }

    printf("%-8s %-12s %s\n", "Rodada", "Resultado", "Tiros validos");
    for (i = 0; i < qtdPartidas; i++) {
        printf("%-8d %-12s %d\n",
               historico[i].rodada,
               historico[i].resultado == VITORIA ? "Vitoria" : "Desistencia",
               historico[i].qtdTiros);
    }
    printf("Total de partidas: %d\n\n", qtdPartidas);
}

int lerJogada(int tabuleiroJogadas[LINHAS][COLUNAS]) {
    long long entrada;
    int l, c;

    while (1) {
        printf("Digite a linha (1 a 10, ou 0 para desistir): ");
        entrada = lerInteiro();

        if (entrada == -2147483649LL || entrada == 0) {
            return JOGADA_DESISTENCIA;
        }
        if (entrada == 2147483649LL) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            continue;
        }
        l = (int)entrada;
        if (l < 1 || l > LINHAS) {
            printf("Linha fora do tabuleiro. Tente novamente.\n");
            continue;
        }

        printf("Digite a coluna (1 a 10): ");
        entrada = lerInteiro();

        if (entrada == -2147483649LL) {
            return JOGADA_DESISTENCIA;
        }
        if (entrada == 2147483649LL) {
            printf("Entrada invalida. Digite uma coluna numerica.\n");
            continue;
        }
        c = (int)entrada;
        if (c < 1 || c > COLUNAS) {
            printf("Coluna fora do tabuleiro. Tente novamente.\n");
            continue;
        }

        l--;
        c--;

        if (tabuleiroJogadas[l][c] != VAZIO) {
            printf("Essa coordenada ja foi utilizada. Tente novamente.\n");
            continue;
        }

        return l * COLUNAS + c;
    }
}

struct Partida jogarPartida(
    int tabuleiroNavios[LINHAS][COLUNAS],
    int tabuleiroJogadas[LINHAS][COLUNAS],
    struct Navio frota[QTD_NAVIOS]
) {
    int linha, coluna, resultado, posicao;
    int tirosValidos = 0;
    int desistiu = 0;
    int restantes, estado;
    struct Partida registro;

    while (verificarFimDePartida(frota, desistiu) == EM_ANDAMENTO) {
        restantes = contarNaviosRestantes(frota);

        mostrarTabuleiroJogadas(tabuleiroJogadas);
        printf("\nTiros validos: %d\n", tirosValidos);
        printf("Navios nao afundados: %d\n", restantes);

        posicao = lerJogada(tabuleiroJogadas);
        if (posicao == JOGADA_DESISTENCIA) {
            desistiu = 1;
            break;
        }
        linha = posicao / COLUNAS;
        coluna = posicao % COLUNAS;

        resultado = realizarTiro(
            tabuleiroNavios, tabuleiroJogadas, frota, linha, coluna
        );

        if (resultado == TIRO_INVALIDO) {
            printf("Tiro invalido. Tente novamente.\n");
            continue;
        }

        tirosValidos++;

        if (resultado == AGUA) {
            printf("Agua!\n");
        } else if (resultado == ACERTO) {
            printf("Acertou!\n");
        } else if (resultado == AFUNDOU) {
            printf("Afundou!\n");
        }
    }

    estado = verificarFimDePartida(frota, desistiu);

    if (estado == VITORIA) {
        printf("\nVitoria! Todos os navios foram afundados.\n");
    } else {
        printf("\nPartida encerrada por desistencia.\n");
    }

    printf("Total de tiros validos: %d\n", tirosValidos);
    mostrarTabuleiroCompleto(tabuleiroNavios, tabuleiroJogadas);

    registro.rodada = 0;
    registro.resultado = estado;
    registro.qtdTiros = tirosValidos;
    return registro;
}

int main(void) {
    int opcao = 0;
    int tabuleiroNavios[LINHAS][COLUNAS];
    int tabuleiroJogadas[LINHAS][COLUNAS];
    struct Navio frota[QTD_NAVIOS];
    struct Partida historico[MAX_PARTIDAS];
    struct Partida partida;
    int qtdPartidas = 0;

    srand((unsigned int)time(NULL));
    limparTabuleiros(tabuleiroNavios, tabuleiroJogadas);

    printf("Bem vindo ao Batalha Naval\n");

    do {
        long long entrada;

        menuInicial();
        entrada = lerInteiro();

        if (entrada == -2147483649LL) {
            break;
        }
        if (entrada == 2147483649LL) {
            printf("Digite uma opcao numerica valida.\n");
            continue;
        }
        opcao = (int)entrada;

        switch (opcao) {
        case 1:
            limparTabuleiros(tabuleiroNavios, tabuleiroJogadas);

            if (gerarFrota(tabuleiroNavios, tabuleiroJogadas,
                           frota, MAX_TENTATIVAS)) {
                printf("Nova partida gerada.\n");
                partida = jogarPartida(tabuleiroNavios, tabuleiroJogadas, frota);

                if (qtdPartidas < MAX_PARTIDAS) {
                    partida.rodada = qtdPartidas + 1;
                    historico[qtdPartidas] = partida;
                    qtdPartidas++;
                } else {
                    printf("Historico cheio. Esta partida nao foi registrada.\n");
                }
            } else {
                printf("Falha ao gerar a frota dentro do limite de tentativas.\n");
                printf("Escolha 1 para tentar novamente.\n");
            }
            break;
        case 2:
            exibirHistorico(historico, qtdPartidas);
            break;
        case 3:
            printf("Saindo do jogo\n");
            break;
        default:
            printf("Opcao invalida, escolha 1, 2 ou 3.\n");
        }
    } while (opcao != 3);

    return 0;
}
