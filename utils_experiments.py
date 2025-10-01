#!/usr/bin/env python3
# utils_experiments.py
# Utilitários para rodar os experimentos: chamam os executáveis, parseiam arquivos de saída.

import subprocess
import math
import glob
import os
import time

def run_auxiliar(n1, m1, n2, m2):
    """Chama ./auxiliar n1 m1 n2 m2 e retorna (fname1, fname2)"""
    cmd = ['./auxiliar', str(n1), str(m1), str(n2), str(m2)]
    proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if proc.returncode != 0:
        raise RuntimeError(f"auxiliar falhou: {proc.stderr}")
    # nomes padrão: M1_{n1}x{m1}.txt e M2_{n2}x{m2}.txt
    f1 = f"M1_{n1}x{m1}.txt"
    f2 = f"M2_{n2}x{m2}.txt"
    if not (os.path.exists(f1) and os.path.exists(f2)):
        raise RuntimeError("Arquivos de matriz esperados não foram gerados.")
    return f1, f2

def parse_sequencial_time(result_fname):
    """Lê o arquivo de resultado sequencial: retorna o tempo (última linha) em float"""
    with open(result_fname, 'r') as f:
        lines = [l.strip() for l in f.readlines() if l.strip() != ""]
    if not lines:
        raise RuntimeError(f"Arquivo vazio: {result_fname}")
    last = lines[-1]
    return float(last)

def parse_parallel_time_from_parts(glob_pattern="result_part_*.txt"):
    """Procura todos result_part_*.txt e retorna o *maior* tempo entre os arquivos (última linha de cada)."""
    files = sorted(glob.glob(glob_pattern))
    if not files:
        raise RuntimeError("Nenhum result_part_*.txt encontrado.")
    max_t = 0.0
    for f in files:
        with open(f, 'r') as fh:
            lines = [l.strip() for l in fh.readlines() if l.strip() != ""]
        if not lines:
            raise RuntimeError(f"Arquivo parte vazio: {f}")
        t = float(lines[-1])
        if t > max_t:
            max_t = t
    return max_t

def cleanup_result_parts():
    for f in glob.glob("result_part_*.txt"):
        try:
            os.remove(f)
        except:
            pass

def run_sequencial_and_get_time(fA, fB, outname="result_seq_tmp.txt"):
    cmd = ['./sequencial', fA, fB, outname]
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if p.returncode != 0:
        raise RuntimeError(f"sequencial falhou: {p.stderr}")
    t = parse_sequencial_time(outname)
    try:
        os.remove(outname)
    except:
        pass
    return t

def run_parallel_threads_and_get_time(fA, fB, P):
    cleanup_result_parts()
    cmd = ['./paralelo_threads', fA, fB, str(P)]
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if p.returncode != 0:
        raise RuntimeError(f"paralelo_threads falhou: {p.stderr}")
    # dar pequeno delay para que arquivos sejam fechados
    time.sleep(0.05)
    t = parse_parallel_time_from_parts()
    cleanup_result_parts()
    return t

def run_parallel_processes_and_get_time(fA, fB, P):
    cleanup_result_parts()
    cmd = ['./paralelo_processos', fA, fB, str(P)]
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if p.returncode != 0:
        raise RuntimeError(f"paralelo_processos falhou: {p.stderr}")
    time.sleep(0.05)
    t = parse_parallel_time_from_parts()
    cleanup_result_parts()
    return t
