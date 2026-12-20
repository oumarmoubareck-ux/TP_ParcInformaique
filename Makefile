CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
SRC      := $(wildcard *.cpp)
OBJ      := $(SRC:.cpp=.o)
TARGET   := gestion_parc

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
