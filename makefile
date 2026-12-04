CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = duel_simulator
SRC = duel_simulator.cpp

.PHONY: all run debug release clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -O2 $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: $(SRC)
	$(CXX) $(CXXFLAGS) -g -O0 $(SRC) -o $(TARGET)

release: $(SRC)
	$(CXX) $(CXXFLAGS) -O3 -DNDEBUG $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o
