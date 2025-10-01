#!/usr/bin/env python3
# run_experiments_E1.py
# Executa E1: aumenta tamanho (100x100, 200x200, 400x400, ...) até que sequencial >= 120s.
# Para cada tamanho: gera matrizes, executa 10x cada (sequencial, threads, processos), calcula média.
# Salva CSV "E1_results.csv" e gera gráfico "E1_plot.png".

import csv
import math
import sys
import os
from utils_experiments import (run_auxiliar, run_sequencial_and_get_time,
                               run_parallel_threads_and_get_time, run_parallel_processes_and_get_time)

import matplotlib.pyplot as plt

def mean(lst):
    return sum(lst)/len(lst) if lst else float('nan')

def main():
    start_n = 100
    cur_n = start_n
    results = []  # rows: (n, program, mean_time, times_list)
    # Vamos dobrar até sequencial >= 120s (2 minutos).
    found_size = None
    while True:
        print(f"\n==== Testando tamanho {cur_n} x {cur_n} ====")
        # gerar matrizes compatíveis: M1 n x n, M2 n x n
        fA, fB = run_auxiliar(cur_n, cur_n, cur_n, cur_n)
        total_elements = cur_n * cur_n
        P_default = math.ceil(total_elements / 8.0)
        print(f"P_default = ceil({total_elements}/8) = {P_default}")

        # roda 10 vezes cada implementação, grava tempos
        NREP = 10
        times_seq = []
        times_threads = []
        times_procs = []
        for rep in range(NREP):
            print(f" rep {rep+1}/{NREP} -- sequencial")
            t_seq = run_sequencial_and_get_time(fA, fB, outname="result_seq_tmp.txt")
            times_seq.append(t_seq)
            print(f"   -> {t_seq:.6f} s")

            print(f" rep {rep+1}/{NREP} -- paralelo_threads (P={P_default})")
            t_thr = run_parallel_threads_and_get_time(fA, fB, P_default)
            times_threads.append(t_thr)
            print(f"   -> {t_thr:.6f} s")

            print(f" rep {rep+1}/{NREP} -- paralelo_processos (P={P_default})")
            t_pr = run_parallel_processes_and_get_time(fA, fB, P_default)
            times_procs.append(t_pr)
            print(f"   -> {t_pr:.6f} s")

        mseq = mean(times_seq)
        mthr = mean(times_threads)
        mpr = mean(times_procs)

        results.append((cur_n, "Sequencial", mseq, times_seq))
        results.append((cur_n, "Threads", mthr, times_threads))
        results.append((cur_n, "Processos", mpr, times_procs))

        print(f"==> médias para {cur_n}: seq={mseq:.6f} s thr={mthr:.6f} s pr={mpr:.6f} s")

        # encerra se sequencial médio >= 120s
        if mseq >= 120.0:
            found_size = cur_n
            print(f"\nTamanho escolhido para E1 (sequencial >= 120s): {found_size}")
            break
        # senão dobra o tamanho e repete
        cur_n *= 2

    # salvar CSV
    csv_fname = "E1_results.csv"
    with open(csv_fname, "w", newline="") as cf:
        w = csv.writer(cf)
        w.writerow(["n", "program", "mean_time_seconds"])
        for (n, prog, mean_t, _list) in results:
            w.writerow([n, prog, f"{mean_t:.9f}"])
    print(f"CSV salvo: {csv_fname}")

    # plot
    # construir arrays por programa
    ns = sorted(set([r[0] for r in results]))
    prog_names = ["Sequencial", "Threads", "Processos"]
    data = {p:[] for p in prog_names}
    for n in ns:
        for p in prog_names:
            # encontrar entry
            for (nn, prog, mean_t, _) in results:
                if nn==n and prog==p:
                    data[p].append(mean_t)
                    break

    plt.figure()
    for p in prog_names:
        plt.plot(ns, data[p], marker='o', label=p)  # não definir cores
    plt.xlabel("n (matriz final n x n)")
    plt.ylabel("Tempo médio (s) - 10 repetições")
    plt.title("E1: tempo médio vs tamanho da matriz")
    plt.legend()
    plt.grid(True)
    plt.savefig("E1_plot.png")
    print("Gráfico salvo: E1_plot.png")

    print("\nFim E1. Tamanho escolhido para E2 (sequencial ≈ 2 minutos):", found_size)

if __name__ == "__main__":
    main()
