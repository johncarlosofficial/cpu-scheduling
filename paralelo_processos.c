// paralelo_processos.c
// Uso: ./paralelo_processos arquivoM1 arquivoM2 P
// Cria ceil((n1*m2)/P) processos (fork) e cada processo grava result_part_<id>.txt
// Cada processo mede o tempo do seu calculo (inicia imediatamente ao entrar no processo filho).

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

void ler_matriz(const char *fname, int *pn, int *pm, double **mat) {
    FILE *f = fopen(fname, "r");
    if (!f) { perror(fname); exit(EXIT_FAILURE); }
    if (fscanf(f, "%d %d", pn, pm) != 2) { fprintf(stderr, "Formato invalido em %s\n", fname); exit(EXIT_FAILURE); }
    int n = *pn, m = *pm;
    *mat = malloc(sizeof(double) * n * m);
    for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) {
        if (fscanf(f, "%lf", &(*mat)[i*m + j]) != 1) { fprintf(stderr, "Erro lendo elemento em %s\n", fname); exit(EXIT_FAILURE); }
    }
    fclose(f);
}

double now_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Uso: %s arquivoM1 arquivoM2 P\n", argv[0]);
        return 1;
    }
    int P = atoi(argv[3]);
    if (P <= 0) { fprintf(stderr, "P deve ser > 0\n"); return 1; }

    int n1,m1,n2,m2;
    double *A,*B;
    ler_matriz(argv[1], &n1, &m1, &A);
    ler_matriz(argv[2], &n2, &m2, &B);
    if (m1 != n2) { fprintf(stderr, "Dimensoes incompativeis\n"); return 1; }

    int total = n1 * m2;
    int parts = (total + P - 1) / P;

    // Antes de criar processos: por enunciado, devemos ler e fechar os arquivos (já feito).
    // Agora criamos processos
    pid_t *pids = malloc(sizeof(pid_t) * parts);
    for (int s = 0; s < parts; ++s) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); exit(EXIT_FAILURE); }
        if (pid == 0) {
            // filho
            int start = s * P;
            int end = start + P - 1;
            if (end >= total) end = total - 1;

            double tstart = now_seconds();

            char fname[256];
            snprintf(fname, sizeof(fname), "result_part_%d.txt", s);
            FILE *f = fopen(fname, "w");
            if (!f) { perror("fopen filho"); _exit(1); }
            fprintf(f, "%d %d\n", n1, m2);

            for (int idx = start; idx <= end; ++idx) {
                int i = idx / m2;
                int j = idx % m2;
                double sum = 0.0;
                for (int kk = 0; kk < m1; ++kk) sum += A[i*m1 + kk] * B[kk*m2 + j];
                fprintf(f, "%d %d %.12f\n", i+1, j+1, sum);
            }
            double tend = now_seconds();
            fprintf(f, "%.9f\n", tend - tstart);
            fclose(f);
            // liberar memoria e sair
            free(A); free(B); free(pids);
            _exit(0);
        } else {
            // pai
            pids[s] = pid;
        }
    }

    // pai espera todos
    for (int s = 0; s < parts; ++s) {
        int status;
        waitpid(pids[s], &status, 0);
    }

    printf("Processos finalizados: %d segmentos (P=%d). Arquivos: result_part_0..result_part_%d.txt\n", parts, P, parts-1);

    free(A); free(B); free(pids);
    return 0;
}
