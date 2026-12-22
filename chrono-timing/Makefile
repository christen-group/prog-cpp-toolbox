# Build: make        Run: ./chrono-timing
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := 

chrono-timing: chrono-timing.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

clean:
	rm -f chrono-timing

.PHONY: clean
