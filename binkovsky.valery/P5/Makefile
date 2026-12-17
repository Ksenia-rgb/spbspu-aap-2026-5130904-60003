CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pedantic -I../common

TARGET = p5
SOURCES = main.cpp ../common/rectangle.cpp ../common/triangle.cpp ../common/complexquad.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
