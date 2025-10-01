#!/bin/bash
# Uso: ./merge_result.sh n m output_filename
# Ex.: ./merge_result.sh 3 3 result_merged.txt
# Assume arquivos result_part_0.txt ... result_part_k.txt existem.
# O script coleta todas as linhas "i j valor" de todos os partes, ordena por i j e grava o tempo total como soma
# OBS: o enunciado permite juntar fora do programa; este script é só utilidade.

if [ "$#" -ne 3 ]; then
  echo "Uso: $0 n m output_file"
  exit 1
fi
n=$1
m=$2
out=$3

# coletar todas as linhas que tem 3 campos (i j valor)
tmp=$(mktemp)
for f in result_part_*.txt; do
  awk 'NF==3 {print $1" "$2" "$3}' "$f" >> "$tmp"
done

# ordenar por i then j (numerico) e remover duplicatas caso existam
sort -n -k1,1 -k2,2 "$tmp" > "${tmp}_sorted"

# gravar header e conteudo
echo "$n $m" > "$out"
cat "${tmp}_sorted" >> "$out"

# opcional: juntar tempos (somar tempos dos arquivos)
total_time=0
for f in result_part_*.txt; do
  last=$(tail -n1 "$f")
  total_time=$(awk -v a="$total_time" -v b="$last" 'BEGIN{printf "%.9f", a+b}')
done
echo "$total_time" >> "$out"

rm "$tmp" "${tmp}_sorted"
echo "Arquivo final: $out (tempo somado = $total_time s)"
