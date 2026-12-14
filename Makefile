all: kino

kino: main.o film.o
	gcc main.o film.o -o kino

main.o: main.c film.h
	gcc -c main.c

film.o: film.c film.h
	gcc -c film.c

clean:
	rm -f *.o kino
