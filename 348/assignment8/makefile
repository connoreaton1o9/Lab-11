cc = gcc
cflags = -Wall -Werror -std=c11

all: part1 part2

part1: part1.c
	$(cc) $(cflags) part1.c -o part1

part2: part2.c
	$(cc) $(cflags) part2.c -o part2

run1: part1
	./part1

run2: part2
	./part2

clean:
	rm -f part1 part2 *.o

