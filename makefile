CC=g++
V =-std=c++11
all:  duel.o
	$(CC) $(V) duel.o -o a.out

main: duel.o 
	$(CC) -c $(V) duel.cpp
