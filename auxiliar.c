// auxiliar.c
// Uso: ./auxiliar n1 m1 n2 m2
// Gera arquivos: M1_n1_m1.txt e M2_n2_m2.txt

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void gerar_matriz(const char *fname, int n, int m) {
    FILE *f = fopen(fname, "w");
    if (!f) { perror("fopen"); exit(EXIT_FAILURE); }
    fprintf(f, "%d %d\n", n, m);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            double val = ((double)rand() / RAND_MAX) * 10.0; // 0..10
            if (j) fprintf(f, " ");
            fprintf(f, "%.6f", val);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Uso: %s n1 m1 n2 m2\n", argv[0]);
        return 1;
    }
    int n1 = atoi(argv[1]), m1 = atoi(argv[2]), n2 = atoi(argv[3]), m2 = atoi(argv[4]);
    if (m1 != n2) {
        fprintf(stderr, "Dimensoes incompativeis para multiplicacao: m1 (%d) != n2 (%d)\n", m1, n2);
        return 1;
    }
    srand((unsigned)(time(NULL) ^ getpid()));
    char f1[256], f2[256];
    snprintf(f1, sizeof(f1), "M1_%dx%d.txt", n1, m1);
    snprintf(f2, sizeof(f2), "M2_%dx%d.txt", n2, m2);
    gerar_matriz(f1, n1, m1);
    gerar_matriz(f2, n2, m2);
    printf("Arquivos gerados: %s , %s\n", f1, f2);
    return 0;
}
