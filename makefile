CC=g++

all: duel_simulator.o
	$(CC) -std=c++11 duel_simulator.o

duel_simulator.o: duel_simulator.cpp
	$(CC) -c -std=c++11 duel_simulator.cpp

clean: 
	rm *.o *.out
