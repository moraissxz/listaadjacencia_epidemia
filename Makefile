all:
	gcc -ggdb -Werror -pg -Wextra -std=gnu11 -Wno-unused-result -mglibc -Wuninitialized -march=x86-64 -Wpedantic -Wall -o vinicius_franco_t1_b1_listaadjacencia_epidemia vinicius_franco_t1_b1_listaadjacencia_epidemia.c

clean:
	rm -vf vinicius_franco_t1_b1_listaadjacencia_epidemia vinicius_franco_t1_b1_listaadjacencia_epidemia.1por1.saida.* vinicius_franco_t1_b1_listaadjacencia_epidemia.total.saida.*