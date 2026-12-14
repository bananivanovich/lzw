CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall

all: lzw

lzw: main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f lzw

.PHONY: all clean