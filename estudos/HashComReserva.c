// Tabela hash com reserva, rehash de uma tentativa e lista encadeada.
// Uso: sem argumentos, reserva. Use rehash ou lista para estudar outro modelo.
// Acrescente estudo para mostrar as estatísticas ao fim da entrada.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Celula {
    char pais[100];
    struct Celula *prox;
} Celula;

typedef struct {
    char tabela[14][100];
    Celula *listas[11];
    int numReserva;
    int modelo; // 0: reserva, 1: rehash, 2: lista
} Tabela;

// Soma os códigos dos caracteres e calcula a posição principal, de 0 a 10.
int hash(char *pais) {
    int soma = 0;
    for (int i = 0; pais[i] != '\0'; i++) {
        soma += (unsigned char) pais[i];
    }
    return soma % 11;
}

// Calcula a única posição alternativa e volta ao índice 0 após o último índice.
int reh(int pos) {
    return (pos + 1) % 11;
}

// Devolve a posição da chave, ou -1. No encadeamento, devolve o índice da lista.
int pesquisar(Tabela *t, char *pais) {
    int pos = hash(pais);
    if (t->modelo == 2) {
        for (Celula *i = t->listas[pos]; i != NULL; i = i->prox) {
            if (strcmp(i->pais, pais) == 0) return pos;
        }
    } else if (strcmp(t->tabela[pos], pais) == 0) {
        return pos;
    } else if (t->modelo == 1) {
        // A primeira posição pode ter ficado vazia após uma remoção.
        pos = reh(pos);
        if (strcmp(t->tabela[pos], pais) == 0) return pos;
    } else if (t->tabela[pos][0] != '\0') {
        for (int i = 11; i < 11 + t->numReserva; i++) {
            if (strcmp(t->tabela[i], pais) == 0) return i;
        }
    }
    return -1;
}

// Rejeita duplicatas e usa a reserva, a posição alternativa ou a lista em caso de colisão.
int inserir(Tabela *t, char *pais) {
    if (pesquisar(t, pais) != -1) return 0;
    int pos = hash(pais);

    if (t->modelo == 2) {
        Celula *nova = malloc(sizeof(Celula));
        if (nova == NULL) return 0;
        sprintf(nova->pais, "%s", pais);
        nova->prox = t->listas[pos];
        t->listas[pos] = nova;
        return 1;
    }

    if (t->tabela[pos][0] != '\0') {
        if (t->modelo == 1) {
            pos = reh(pos);
            if (t->tabela[pos][0] != '\0') return 0;
        } else {
            if (t->numReserva == 3) return 0;
            pos = 11 + t->numReserva;
            t->numReserva++;
        }
    }
    sprintf(t->tabela[pos], "%s", pais);
    return 1;
}

// Desloca os elementos após a vaga liberada e atualiza o tamanho da reserva.
void compactarReserva(Tabela *t, int pos) {
    int ultima = 11 + t->numReserva - 1;
    for (int i = pos; i < ultima; i++) {
        sprintf(t->tabela[i], "%s", t->tabela[i + 1]);
    }
    t->tabela[ultima][0] = '\0';
    t->numReserva--;
}

// Retira a chave. Na reserva, promove uma chave com o mesmo hash se a vaga principal for liberada.
int remover(Tabela *t, char *pais) {
    int pos = pesquisar(t, pais);
    if (pos == -1) return 0;

    if (t->modelo == 2) {
        Celula **ligacao = &t->listas[pos];
        while (strcmp((*ligacao)->pais, pais) != 0) {
            ligacao = &(*ligacao)->prox;
        }
        Celula *removida = *ligacao;
        *ligacao = removida->prox;
        free(removida);
    } else if (t->modelo == 1) {
        t->tabela[pos][0] = '\0';
    } else if (pos >= 11) {
        compactarReserva(t, pos);
    } else {
        int fim = 11 + t->numReserva;
        int i = 11;
        while (i < fim && hash(t->tabela[i]) != pos) {
            i++;
        }
        if (i == fim) {
            t->tabela[pos][0] = '\0';
        } else {
            sprintf(t->tabela[pos], "%s", t->tabela[i]);
            compactarReserva(t, i);
        }
    }
    return 1;
}

// Mostra as posições da tabela. No encadeamento, lista as chaves de cada posição.
void mostrar(Tabela *t) {
    if (t->modelo == 2) {
        for (int i = 0; i < 11; i++) {
            printf("%d Principal", i);
            if (t->listas[i] == NULL) printf(" -");
            for (Celula *p = t->listas[i]; p != NULL; p = p->prox) {
                printf(" %s", p->pais);
            }
            printf("\n");
        }
    } else {
        int fim = t->modelo == 0 ? 14 : 11;
        for (int i = 0; i < fim; i++) {
            char *area = i < 11 ? "Principal" : "Reserva";
            char *pais = t->tabela[i][0] == '\0' ? "-" : t->tabela[i];
            printf("%d %s %s\n", i, area, pais);
        }
    }
}

// Libera as células alocadas pelas listas. Os vetores fazem parte da estrutura.
void liberar(Tabela *t) {
    for (int i = 0; i < 11; i++) {
        while (t->listas[i] != NULL) {
            Celula *p = t->listas[i];
            t->listas[i] = p->prox;
            free(p);
        }
    }
}

// Conta as células da lista de uma posição. Um índice inválido retorna zero.
int tamanhoLista(Tabela *t, int pos) {
    if (pos < 0 || pos >= 11) return 0;
    int tamanho = 0;
    for (Celula *p = t->listas[pos]; p != NULL; p = p->prox) {
        tamanho++;
    }
    return tamanho;
}

// Conta todas as chaves, inclusive as que estão na reserva ou em listas.
int contar(Tabela *t) {
    int total = 0;
    if (t->modelo == 2) {
        for (int i = 0; i < 11; i++) {
            total += tamanhoLista(t, i);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            if (t->tabela[i][0] != '\0') total++;
        }
        total += t->numReserva;
    }
    return total;
}

// Divide o total de chaves pelas 11 posições principais. Pode passar de 1.
double fatorCarga(Tabela *t) {
    return (double) contar(t) / 11;
}

// Esvazia a tabela e libera seus nós, preservando o modelo escolhido.
void limpar(Tabela *t) {
    liberar(t);
    for (int i = 0; i < 14; i++) {
        t->tabela[i][0] = '\0';
    }
    t->numReserva = 0;
}

// Lê comandos até o EOF. Sem argumentos usa reserva, e estudo imprime estatísticas.
int main(int argc, char *argv[]) {
    Tabela t = {0};
    if (argc > 1 && strcmp(argv[1], "rehash") == 0) {
        t.modelo = 1;
    } else if (argc > 1 && strcmp(argv[1], "lista") == 0) {
        t.modelo = 2;
    }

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
    if ((argc > 1 && strcmp(argv[1], "estudo") == 0)
        || (argc > 2 && strcmp(argv[2], "estudo") == 0)) {
        printf("Quantidade: %d\n", contar(&t));
        printf("Fator de carga: %.2f\n", fatorCarga(&t));
        if (t.modelo == 0) {
            printf("Posicoes livres na reserva: %d\n", 3 - t.numReserva);
        } else if (t.modelo == 2) {
            for (int i = 0; i < 11; i++) {
                printf("Lista %d: %d\n", i, tamanhoLista(&t, i));
            }
        }
    }
    limpar(&t);
    return 0;
}
