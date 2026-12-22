# Build: make     Then run, for example:  ./sanitizers-address heap-overflow
# Three builds of the same program, one per sanitizer (they cannot be combined).
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O1 -g -fno-omit-frame-pointer -Wall -Wextra $(STDLIB)

all: sanitizers-address sanitizers-undefined sanitizers-thread

sanitizers-address: sanitizers.cpp
	$(CXX) $(CXXFLAGS) -fsanitize=address $< -o $@

sanitizers-undefined: sanitizers.cpp
	$(CXX) $(CXXFLAGS) -fsanitize=undefined $< -o $@

sanitizers-thread: sanitizers.cpp
	$(CXX) $(CXXFLAGS) -pthread -fsanitize=thread $< -o $@

demo: all
	-./sanitizers-address heap-overflow
	-./sanitizers-address use-after-free
	-./sanitizers-undefined signed-overflow
	-./sanitizers-thread data-race

clean:
	rm -rf sanitizers-address sanitizers-undefined sanitizers-thread *.dSYM

.PHONY: all demo clean
