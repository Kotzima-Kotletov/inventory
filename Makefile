CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g 
TARGET = inv

all: $(TARGET)

$(TARGET) : inventory.cpp
	$(CXX) $(CXXFLAGS) inventory.cpp -o $(TARGET)

claen:
	rm -f $(TARGET) 

.PHONY: all clean