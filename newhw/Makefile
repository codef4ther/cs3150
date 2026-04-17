CXX = g++
CXXFLAGS = -std=c++17 -g
TARGET = solution
SRC = starter.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) game_output.csv

test: $(TARGET)
	python3 -m pytest test_game.py

.PHONY: all clean test