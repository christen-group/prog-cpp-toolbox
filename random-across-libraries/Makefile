# Build: make        Run: ./random-across-libraries
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := 

random-across-libraries: random-across-libraries.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

clean:
	rm -f random-across-libraries

.PHONY: clean
