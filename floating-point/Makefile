# Build: make          Run: ./floating-point
# Compare with -ffast-math: make compare
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    :=

floating-point: floating-point.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

floating-point-fastmath: floating-point.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) -ffast-math $< -o $@

compare: floating-point floating-point-fastmath
	@echo "== standard"; ./floating-point
	@echo "== -ffast-math"; ./floating-point-fastmath

clean:
	rm -f floating-point floating-point-fastmath

.PHONY: compare clean
