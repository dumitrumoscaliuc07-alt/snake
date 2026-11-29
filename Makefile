CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

OBJECTS = apple.o board.o direction.o game_engine.o painter.o point.o snake.o main.o

.PHONY: all clean

all: SnakeGame

SnakeGame: $(OBJECTS)
	$(CXX) -o Snake.exe $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o *.exe
