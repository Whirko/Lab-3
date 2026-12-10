CFLAGS = -std=c11 -Wall -Wextra -pedantic

program: Main.o stack.o sort.o file_io.o
	gcc -o program Main.o stack.o sort.o file_io.o

Main.o: Main.c stack.h sort.h file_io.h
	gcc $(CFLAGS) -c Main.c

stack.o: stack.c stack.h
	gcc $(CFLAGS) -c stack.c

sort.o: sort.c sort.h stack.h
	gcc $(CFLAGS) -c sort.c

file_io.o: file_io.c file_io.h stack.h
	gcc $(CFLAGS) -c file_io.c

clean:
	rm -f *.o program

.PHONY: clean