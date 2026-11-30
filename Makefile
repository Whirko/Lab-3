CFLAGS = -std=c11 -Wall -Wextra -pedantic

program: Main.o stack.o sort.o
	gcc -o program Main.o stack.o sort.o

Main.o: Main.c stack.h sort.h
	gcc $(CFLAGS) -c Main.c

stack.o: stack.c stack.h
	gcc $(CFLAGS) -c stack.c

sort.o: sort.c sort.h stack.h
	gcc $(CFLAGS) -c sort.c
