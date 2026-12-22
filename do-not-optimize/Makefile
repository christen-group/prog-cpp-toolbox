# Build: make        Run: ./do-not-optimize
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := -O3

do-not-optimize: do-not-optimize.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

clean:
	rm -f do-not-optimize

.PHONY: clean
