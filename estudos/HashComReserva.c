#include <stdio.h>
#include <string.h>

typedef struct {
    char tabela[14][100]; // 11 posições principais e 3 de reserva
    int numReserva;
} Tabela;

int hash(char *pais) {
    int soma = 0;
    for (int i = 0; pais[i] != '\0'; i++) {
        soma += (unsigned char) pais[i];
    }
    return soma % 11;
}

int pesquisar(Tabela *t, char *pais) {
    int i = hash(pais);
    int resp = -1;

    if (strcmp(t->tabela[i], pais) == 0) {
        resp = i;
    } else if (t->tabela[i][0] != '\0') {
        for (int j = 0; j < t->numReserva && resp == -1; j++) {
            if (strcmp(t->tabela[11 + j], pais) == 0) {
                resp = 11 + j;
            }
        }
    }

    return resp;
}

int inserir(Tabela *t, char *pais) {
    int resp = 0;
    int i = hash(pais);

    if (pesquisar(t, pais) == -1) {
        if (t->tabela[i][0] == '\0') {
            sprintf(t->tabela[i], "%s", pais);
            resp = 1;
        } else if (t->numReserva < 3) {
            sprintf(t->tabela[11 + t->numReserva], "%s", pais);
            t->numReserva++;
            resp = 1;
        }
    }

    return resp;
}

int remover(Tabela *t, char *pais) {
    int pos = pesquisar(t, pais);
    if (pos == -1) {
        return 0;
    }

    if (pos < 11) {
        // Procura na reserva um país que tenha a mesma posição principal.
        int j = 11;
        while (j < 11 + t->numReserva && hash(t->tabela[j]) != pos) {
            j++;
        }

        if (j == 11 + t->numReserva) {
            t->tabela[pos][0] = '\0';
            return 1;
        }

        sprintf(t->tabela[pos], "%s", t->tabela[j]);
        pos = j;
    }

    // Fecha o espaço deixado na reserva.
    for (int k = pos; k < 11 + t->numReserva - 1; k++) {
        sprintf(t->tabela[k], "%s", t->tabela[k + 1]);
    }
    t->numReserva--;
    t->tabela[11 + t->numReserva][0] = '\0';

    return 1;
}

void mostrar(Tabela *t) {
    for (int i = 0; i < 14; i++) {
        char *area = i < 11 ? "Principal" : "Reserva";
        char *pais = t->tabela[i][0] == '\0' ? "-" : t->tabela[i];
        printf("%d %s %s\n", i, area, pais);
    }
}

int main(void) {
    Tabela t = {0};
    char linha[256], pais[100], comando;
    while (fgets(linha, sizeof linha, stdin) != NULL) {
        int lidos = sscanf(linha, " %c %99[^\r\n]", &comando, pais);
        if (lidos >= 1 && comando == 'M') {
            mostrar(&t);
        } else if (lidos == 2) {
            // Espaços no fim da linha não fazem parte do nome.
            int fim = 0;
            while (pais[fim] != '\0') {
                fim++;
            }
            while (fim > 0 && (pais[fim - 1] == ' ' || pais[fim - 1] == '\t')) {
                pais[--fim] = '\0';
            }

            if (comando == 'I') {
                if (!inserir(&t, pais)) printf("Erro\n");
            } else if (comando == 'P') {
                printf("%s\n", pesquisar(&t, pais) != -1 ? "Sim" : "Nao");
            } else if (comando == 'R') {
                if (!remover(&t, pais)) printf("Erro\n");
            }
        }
    }
    return 0;
}
