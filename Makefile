CC = gcc
CFLAGS = -O2 -Wall -pthread

all: auxiliar sequencial paralelo_threads paralelo_processos

auxiliar: auxiliar.c
	$(CC) -O2 -Wall -o auxiliar auxiliar.c

sequencial: sequencial.c
	$(CC) -O2 -Wall -o sequencial sequencial.c

paralelo_threads: paralelo_threads.c
	$(CC) $(CFLAGS) -o paralelo_threads paralelo_threads.c

paralelo_processos: paralelo_processos.c
	$(CC) -O2 -Wall -o paralelo_processos paralelo_processos.c

clean:
	rm -f auxiliar sequencial paralelo_threads paralelo_processos result_part_*.txt result_merged.txt M1_*.txt M2_*.txt
