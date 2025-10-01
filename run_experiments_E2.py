#!/usr/bin/env python3
# run_experiments_E2.py
# Executa E2: para o tamanho (n x n) encontrado em E1 (ou passado como argumento),
# testa P = [total/32, total/16, total/8, total/4, total/2] (inteiros e >=1).
# Para cada P: executa 10 repetições dos paralelos (threads e processos), média, CSV e gráfico.

import sys
import math
import csv
from utils_experiments import (run_auxiliar, run_parallel_threads_and_get_time, run_parallel_processes_and_get_time)

import matplotlib.pyplot as plt

def mean(lst):
    return sum(lst)/len(lst) if lst else float('nan')

def main():
    if len(sys.argv) >= 2:
        n = int(sys.argv[1])
    else:
        print("Uso: python3 run_experiments_E2.py <n>  (onde matriz é n x n).")
        print("Tentando detectar n=100 por padrão.")
        n = 100

    print(f"Usando tamanho {n}x{n} para E2")
    fA, fB = run_auxiliar(n, n, n, n)
    total = n * n

    # construir lista de P conforme enunciado: comece em total/8; reduza até 1/4 desse valor -> total/32;
    # depois aumente até total/2. Vamos usar a sequência: total/32, total/16, total/8, total/4, total/2
    P_vals = []
    for div in [32, 16, 8, 4, 2]:
        p = math.ceil(total / div)
        if p < 1: p = 1
        if p not in P_vals:
            P_vals.append(p)
    print("P values a testar:", P_vals)

    results = []  # (P, program, mean_time)
    NREP = 10
    for P in P_vals:
        times_thr = []
        times_pr = []
        print(f"\n=== Testando P = {P} (total elements = {total}) ===")
        for rep in range(NREP):
            print(f" rep {rep+1}/{NREP} threads")
            t1 = run_parallel_threads_and_get_time(fA, fB, P)
            times_thr.append(t1)
            print(f"   -> {t1:.6f} s")

            print(f" rep {rep+1}/{NREP} processos")
            t2 = run_parallel_processes_and_get_time(fA, fB, P)
            times_pr.append(t2)
            print(f"   -> {t2:.6f} s")

        results.append((P, "Threads", mean(times_thr)))
        results.append((P, "Processos", mean(times_pr)))
        print(f"medias para P={P}: threads={mean(times_thr):.6f}, processos={mean(times_pr):.6f}")

    # salvar CSV
    csv_fname = "E2_results.csv"
    with open(csv_fname, "w", newline="") as cf:
        w = csv.writer(cf)
        w.writerow(["P", "program", "mean_time_seconds"])
        for (P, prog, mtime) in results:
            w.writerow([P, prog, f"{mtime:.9f}"])
    print("CSV salvo:", csv_fname)

    # plot: tempo médio vs P (P no eixo x)
    P_vals_sorted = sorted(set([r[0] for r in results]))
    prog_names = ["Threads", "Processos"]
    data = {p:[] for p in prog_names}
    for P in P_vals_sorted:
        for pr in prog_names:
            for (PP, pg, mt) in results:
                if PP==P and pg==pr:
                    data[pr].append(mt)
                    break

    plt.figure()
    for pr in prog_names:
        plt.plot(P_vals_sorted, data[pr], marker='o', label=pr)  # não especificar cores
    plt.xlabel("P (número de elementos por thread/processo)")
    plt.ylabel("Tempo médio (s) - 10 repetições")
    plt.title(f"E2: tempo médio vs P (matriz {n}x{n})")
    plt.legend()
    plt.grid(True)
    plt.savefig("E2_plot.png")
    print("Gráfico salvo: E2_plot.png")
    print("Fim E2.")

if __name__ == "__main__":
    main()
