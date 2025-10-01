// paralelo_threads.c
// Uso: ./paralelo_threads arquivoM1 arquivoM2 P
// Cria ceil((n1*m2)/P) threads; cada thread calcula um segmento de P elementos.
// Cada thread grava um arquivo: result_part_<id>.txt que inicia com "n m" (dimensao total),
// depois as linhas "i j valor" correspondentes ao seu segmento, e por fim o tempo do calculo.

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

typedef struct {
    int tid;
    int seg_start; // elemento index (0-based) start
    int seg_end;   // inclusive
    int n1, m1, n2, m2;
    double *A;
    double *B;
} thread_arg_t;

double now_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

void *thread_func(void *arg) {
    thread_arg_t *t = (thread_arg_t*)arg;
    double tstart = now_seconds();

    int n = t->n1, m = t->m2, kdim = t->m1;
    int m2 = t->m2;

    // prepare filename
    char fname[256];
    snprintf(fname, sizeof(fname), "result_part_%d.txt", t->tid);
    FILE *f = fopen(fname, "w");
    if (!f) { perror("fopen thread result"); pthread_exit(NULL); }

    fprintf(f, "%d %d\n", n, m);

    for (int idx = t->seg_start; idx <= t->seg_end; ++idx) {
        int i = idx / m2;
        int j = idx % m2;
        double sum = 0.0;
        for (int kk = 0; kk < kdim; ++kk) sum += t->A[i*kdim + kk] * t->B[kk*m2 + j];
        fprintf(f, "%d %d %.12f\n", i+1, j+1, sum);
    }

    double tend = now_seconds();
    double elapsed = tend - tstart;
    fprintf(f, "%.9f\n", elapsed);
    fclose(f);

    pthread_exit(NULL);
}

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

    pthread_t *threads = malloc(sizeof(pthread_t) * parts);
    thread_arg_t *args = malloc(sizeof(thread_arg_t) * parts);

    for (int s = 0; s < parts; ++s) {
        int start = s * P;
        int end = start + P - 1;
        if (end >= total) end = total - 1;
        args[s].tid = s;
        args[s].seg_start = start;
        args[s].seg_end = end;
        args[s].n1 = n1; args[s].m1 = m1; args[s].n2 = n2; args[s].m2 = m2;
        args[s].A = A; args[s].B = B;

        // Per enunciado: contabilizar tempo logo antes de iniciar cada thread.
        // Aqui cada thread mede o seu próprio tempo internamente desde o começo da execução.
        if (pthread_create(&threads[s], NULL, thread_func, &args[s]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // join
    for (int s = 0; s < parts; ++s) pthread_join(threads[s], NULL);

    printf("Threads finalizadas: %d segmentos (P=%d). Arquivos: result_part_0..result_part_%d.txt\n", parts, P, parts-1);

    free(threads); free(args); free(A); free(B);
    return 0;
}
