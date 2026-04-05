#include <stdio.h>

#define MAX_ALUNOS 60
#define MAX_TOTAL_DISCIPLINAS 500


/*
   Estrutura que representa uma disciplina cursada por um aluno.
   Usada em uma lista encadeada (cada disciplina aponta para a próxima).
   
*/
typedef struct {  
    char nome[50];
    float nota;
    int prox;
} Disciplina;


/* 
   Estrutura que representa um aluno.
   Cada aluno tem uma lista encadeada de disciplinas.
*/
typedef struct {
    int rgm;
    char nome[50];
    int primeiro_disc;
} Aluno;

//Pool global de disciplinas (lista de todas as disciplinas de todos os alunos)
Disciplina pool[MAX_TOTAL_DISCIPLINAS];
int proximo_vazio = 0; // Proxima posição livre no pool de disciplinas


/* 
   Inicializa o sistema:
   - zera a quantidade de alunos
   - marca todas as posições do pool como livres (prox = -1)
*/
void inicializar(Aluno alunos[], int *n) {
    *n = 0;
    for (int i = 0; i < MAX_TOTAL_DISCIPLINAS; i++) {
        pool[i].prox = -1;
    }
}

/*
   Insere um novo aluno mantendo a lista ordenada por RGM (ordenação crescente).
   Permite inserir uma ou mais disciplinas para esse aluno.
*/
void inserir_aluno(Aluno alunos[], int *n) {
    if (*n >= MAX_ALUNOS) {
        printf("Capacidade esgotada.\n");
        return;
    }

    int rgm, i, pos;
    char op;

    printf("RGM: ");
    scanf("%d", &rgm);

//mantem a lista ordenada correta para encontrar a posicçao pelo RGM
    pos = 0;
    while (pos < *n && alunos[pos].rgm < rgm) pos++;

// Desloca os alunos para abrir espaço na posição correta
    for (i = *n; i > pos; i--) alunos[i] = alunos[i - 1];

// Insere os dados básicos do aluno
    alunos[pos].rgm = rgm;
    printf("Nome: ");
    scanf(" %[^\n]", alunos[pos].nome);
    alunos[pos].primeiro_disc = -1;

// Loop para inserir uma ou mais disciplinas
    do {
        if (proximo_vazio < MAX_TOTAL_DISCIPLINAS) {
            printf("Disciplina: ");
            scanf(" %[^\n]", pool[proximo_vazio].nome);
            printf("Nota: ");
            scanf("%f", &pool[proximo_vazio].nota);

// Insere no início da lista encadeada do aluno (inserção fácil)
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

 
// Exibe os dados de um aluno e todas as suas disciplinas.
void exibir_aluno(Aluno a) {
    printf("\n[RGM: %d] %s\n", a.rgm, a.nome);
    int d = a.primeiro_disc;
    if (d == -1) printf("  Sem disciplinas.\n");
    while (d != -1) {
        printf("  - %-15s | Nota: %.2f\n", pool[d].nome, pool[d].nota);
        d = pool[d].prox; // Anda para a próxima disciplina
    }
}

/* 
   Busca um aluno pelo RGM usando busca linear.
   Retorna o índice no vetor ou -1 se não encontrar.
*/
int buscar(Aluno alunos[], int n, int rgm) {
    for (int i = 0; i < n; i++) if (alunos[i].rgm == rgm) return i;
    return -1;
}

/* 
   Remove um aluno pelo RGM.
   Apenas remove do vetor de alunos (não libera as disciplinas do pool).
*/
void remover_aluno(Aluno alunos[], int *n) {
    int rgm, pos, i;
    printf("RGM para remover: ");
    scanf("%d", &rgm);
    pos = buscar(alunos, *n, rgm);

    if (pos == -1) {
        printf("Nao encontrado.\n");
        return;
    }

// Desloca os alunos para preencher o espaço do aluno removido
    for (i = pos; i < (*n) - 1; i++) {
        alunos[i] = alunos[i + 1];
    }
    (*n)--;
    printf("Removido.\n");
}

//programa principal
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
