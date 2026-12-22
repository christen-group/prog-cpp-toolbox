# Build: make          Run: ./auto-vectorisation
# Compare with vectorisation switched off:  make compare
# Show the compiler's vectorisation report: make report
# Needs C++23. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
STDLIB   ?=
CXXFLAGS ?= -std=c++23 -O2 -Wall -Wextra -Wpedantic $(STDLIB)
EXTRA    := -O3 -march=native
IS_CLANG := $(shell $(CXX) --version 2>/dev/null | grep -qi clang && echo yes)
ifeq ($(IS_CLANG),yes)
NOVEC  := -fno-vectorize -fno-slp-vectorize
REPORT := -Rpass=loop-vectorize -Rpass-missed=loop-vectorize -Rpass-analysis=loop-vectorize
else
NOVEC  := -fno-tree-vectorize
REPORT := -fopt-info-vec-all
endif

auto-vectorisation: auto-vectorisation.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $< -o $@

auto-vectorisation-novec: auto-vectorisation.cpp
	$(CXX) $(CXXFLAGS) $(EXTRA) $(NOVEC) $< -o $@

compare: auto-vectorisation auto-vectorisation-novec
	@echo "== vectorised"; ./auto-vectorisation
	@echo "== not vectorised"; ./auto-vectorisation-novec

report:
	$(CXX) $(CXXFLAGS) $(EXTRA) $(REPORT) -c auto-vectorisation.cpp -o /dev/null 2>&1 | grep -E "auto-vectorisation.cpp:[0-9]+" | grep -vi "inlined" || true

clean:
	rm -f auto-vectorisation auto-vectorisation-novec

.PHONY: compare report clean
