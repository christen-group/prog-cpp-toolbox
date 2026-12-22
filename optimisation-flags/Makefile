# Build all variants and compare: make compare
# Variants: -O0, -O1, -O2, -O3, -O3 -march=native, and profile-guided optimisation (PGO).
# Needs C++23. On Ubuntu 24.04: make compare CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -Wall -Wextra -Wpedantic $(STDLIB)
SRC      := optimisation-flags.cpp
IS_CLANG := $(shell $(CXX) --version 2>/dev/null | grep -qi clang && echo yes)
# llvm-profdata: on macOS through xcrun, on Linux possibly with a version suffix
PROFDATA ?= $(shell command -v llvm-profdata || command -v llvm-profdata-18 || echo "xcrun llvm-profdata")

VARIANTS := of-O0 of-O1 of-O2 of-O3 of-O3-native

all: $(VARIANTS) of-pgo

of-O0: $(SRC) ; $(CXX) $(CXXFLAGS) -O0 $< -o $@
of-O1: $(SRC) ; $(CXX) $(CXXFLAGS) -O1 $< -o $@
of-O2: $(SRC) ; $(CXX) $(CXXFLAGS) -O2 $< -o $@
of-O3: $(SRC) ; $(CXX) $(CXXFLAGS) -O3 $< -o $@
of-O3-native: $(SRC) ; $(CXX) $(CXXFLAGS) -O3 -march=native $< -o $@

# Profile-guided optimisation: build instrumented, run once, rebuild with the profile.
ifeq ($(IS_CLANG),yes)
of-pgo: $(SRC)
	$(CXX) $(CXXFLAGS) -O3 -march=native -fprofile-instr-generate $< -o of-pgo-instrumented
	LLVM_PROFILE_FILE=of.profraw ./of-pgo-instrumented > /dev/null
	$(PROFDATA) merge -o of.profdata of.profraw
	$(CXX) $(CXXFLAGS) -O3 -march=native -fprofile-instr-use=of.profdata $< -o $@
else
of-pgo: $(SRC)
	$(CXX) $(CXXFLAGS) -O3 -march=native -fprofile-generate $< -o of-pgo-instrumented
	./of-pgo-instrumented > /dev/null
	$(CXX) $(CXXFLAGS) -O3 -march=native -fprofile-use -fprofile-correction $< -o $@
endif

compare: all
	@for v in $(VARIANTS) of-pgo; do printf "%-14s " $$v; ./$$v; done

clean:
	rm -f $(VARIANTS) of-pgo of-pgo-instrumented of.profraw of.profdata *.gcda

.PHONY: all compare clean
