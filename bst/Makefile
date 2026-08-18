CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET = build/bst

all: $(TARGET)

$(TARGET): bst_int.cpp main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $(TARGET) bst_int.cpp main.cpp

clean:
	rm -rf build

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
