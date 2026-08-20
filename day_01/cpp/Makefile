CXX ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -O2

day_01: day_01.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

run: day_01
	./day_01

clean:
	rm -f day_01

.PHONY: run clean
