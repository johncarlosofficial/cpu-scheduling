// sequencial.c
// Uso: ./sequencial arquivoM1 arquivoM2 arquivoResultado
// Grava tempo total de calculo no final do arquivo resultado.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double now_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

void ler_matriz(const char *fname, int *pn, int *pm, double **mat) {
    FILE *f = fopen(fname, "r");
    if (!f) { perror(fname); exit(EXIT_FAILURE); }
    if (fscanf(f, "%d %d", pn, pm) != 2) { fprintf(stderr, "Formato invalido em %s\n", fname); exit(EXIT_FAILURE); }
    int n = *pn, m = *pm;
    *mat = malloc(sizeof(double) * n * m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (fscanf(f, "%lf", &(*mat)[i*m + j]) != 1) { fprintf(stderr, "Erro lendo elemento em %s\n", fname); exit(EXIT_FAILURE); }
        }
    }
    fclose(f);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Uso: %s arquivoM1 arquivoM2 arquivoResultado\n", argv[0]);
        return 1;
    }
    int n1,m1,n2,m2;
    double *A, *B;
    ler_matriz(argv[1], &n1, &m1, &A);
    ler_matriz(argv[2], &n2, &m2, &B);
    if (m1 != n2) { fprintf(stderr, "Dimensoes incompativeis: %d x %d  e  %d x %d\n", n1,m1,n2,m2); return 1; }

    int n = n1, m = m2, kdim = m1;
    double *C = calloc(n*m, sizeof(double));

    double t0 = now_seconds();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            double sum = 0.0;
            for (int k = 0; k < kdim; ++k) {
                sum += A[i*kdim + k] * B[k*m + j];
            }
            C[i*m + j] = sum;
        }
    }
    double t1 = now_seconds();
    double elapsed = t1 - t0;

    FILE *out = fopen(argv[3], "w");
    if (!out) { perror("fopen result"); exit(EXIT_FAILURE); }
    fprintf(out, "%d %d\n", n, m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            fprintf(out, "%d %d %.12f\n", i+1, j+1, C[i*m + j]);
        }
    }
    fprintf(out, "%.9f\n", elapsed);
    fclose(out);

    free(A); free(B); free(C);
    printf("Resultado gravado em %s (tempo=%.9f s)\n", argv[3], elapsed);
    return 0;
}
