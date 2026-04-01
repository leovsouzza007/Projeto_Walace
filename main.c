#include <stdio.h>

#define MAX_ALUNOS 60
#define MAX_TOTAL_DISCIPLINAS 500

typedef struct {
    char nome[50];
    float nota;
    int prox;
} Disciplina;

typedef struct {
    int rgm;
    char nome[50];
    int primeiro_disc;
} Aluno;

Disciplina pool[MAX_TOTAL_DISCIPLINAS];
int proximo_vazio = 0;

void inicializar(Aluno alunos[], int *n) {
    *n = 0;
    for (int i = 0; i < MAX_TOTAL_DISCIPLINAS; i++) {
        pool[i].prox = -1;
    }
}

void inserir_aluno(Aluno alunos[], int *n) {
    if (*n >= MAX_ALUNOS) {
        printf("Capacidade esgotada.\n");
        return;
    }

    int rgm, i, pos;
    char op;

    printf("RGM: ");
    scanf("%d", &rgm);

    pos = 0;
    while (pos < *n && alunos[pos].rgm < rgm) pos++;

    for (i = *n; i > pos; i--) alunos[i] = alunos[i - 1];

    alunos[pos].rgm = rgm;
    printf("Nome: ");
    scanf(" %[^\n]", alunos[pos].nome);
    alunos[pos].primeiro_disc = -1;

    do {
        if (proximo_vazio < MAX_TOTAL_DISCIPLINAS) {
            printf("Disciplina: ");
            scanf(" %[^\n]", pool[proximo_vazio].nome);
            printf("Nota: ");
            scanf("%f", &pool[proximo_vazio].nota);

            pool[proximo_vazio].prox = alunos[pos].primeiro_disc;
            alunos[pos].primeiro_disc = proximo_vazio;
            
            proximo_vazio++;
        } else {
            printf("Pool cheio.\n");
            break;
        }
        printf("Mais disciplinas? (s/n): ");
        scanf(" %c", &op);
    } while (op == 's' || op == 'S');

    (*n)++;
}

void exibir_aluno(Aluno a) {
    printf("\n[RGM: %d] %s\n", a.rgm, a.nome);
    int d = a.primeiro_disc;
    if (d == -1) printf("  Sem disciplinas.\n");
    while (d != -1) {
        printf("  - %-15s | Nota: %.2f\n", pool[d].nome, pool[d].nota);
        d = pool[d].prox;
    }
}

int buscar(Aluno alunos[], int n, int rgm) {
    for (int i = 0; i < n; i++) if (alunos[i].rgm == rgm) return i;
    return -1;
}

void remover_aluno(Aluno alunos[], int *n) {
    int rgm, pos, i;
    printf("RGM para remover: ");
    scanf("%d", &rgm);
    pos = buscar(alunos, *n, rgm);

    if (pos == -1) {
        printf("Nao encontrado.\n");
        return;
    }

    for (i = pos; i < (*n) - 1; i++) {
        alunos[i] = alunos[i + 1];
    }
    (*n)--;
    printf("Removido.\n");
}

int main() {
    Aluno sala[MAX_ALUNOS];
    int n_alunos = 0;
    int op = -1, rgm_b, p;

    inicializar(sala, &n_alunos);

    while (op != 0) {
        printf("\n1. Inserir | 2. Mostrar | 3. Buscar | 4. Remover | 0. Sair\nOpcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1: inserir_aluno(sala, &n_alunos); break;
            case 2:
                for (int i = 0; i < n_alunos; i++) exibir_aluno(sala[i]);
                break;
            case 3:
                printf("RGM: "); scanf("%d", &rgm_b);
                p = buscar(sala, n_alunos, rgm_b);
                if (p != -1) exibir_aluno(sala[p]);
                else printf("Inexistente.\n");
                break;
            case 4: remover_aluno(sala, &n_alunos); break;
        }
    }
    return 0;
}