CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2

TARGET = lab0.exe
SOURCES = main.cpp counter.cpp utils.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) "$(INPUT)" "$(OUTPUT)"

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe

