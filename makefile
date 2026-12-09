# .out:main.o addition.o subtraction.o division.o multiplication.o
# 	gcc main.o addition.o subtraction.o division.o multiplication.o -o a.out
# main.o:main.c
# 	gcc -c main.c
# addition.o:addition.c
# 	gcc -c addition.c
# subtraction.o:subtraction.c
# 	gcc -c subtraction.c
# division.o:division.c
# 	gcc -c division.c
# multiplication.o:multiplication.c
# 	gcc -c multiplication.c
OBJ:=$(patsubst %.c,%.o,$(wildcard *.c))
Slist.exe:$(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe