# Build: make        Run: ./span
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := 

span: span.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

clean:
	rm -f span

.PHONY: clean
