CC = gcc
CFLAGS = -g -Wall -Wshadow
P0: main.o
	$(CC) $(CFLAGS) -v main.o -o P0
main.o: main.c tree.h node.h
	$(CC) $(CFLAGS) -c main.c tree.h node.h
.PHONY: clean
clean:
	rm *.o P0 *order *.gch
cleanprogram:
	rm *.o P0 *.gch
cleanoutput:
	rm *order
