# Build: make        Run: ./jthread-scaling
# Needs C++23. On Ubuntu 24.04 (libc++ 18, where std::jthread is still marked
# experimental): make CXX=clang++ STDLIB="-stdlib=libc++ -fexperimental-library"
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := -pthread

jthread-scaling: jthread-scaling.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

clean:
	rm -f jthread-scaling

.PHONY: clean
