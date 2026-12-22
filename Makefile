# Builds every entry. On Ubuntu 24.04: make CXX=clang++ STDLIB=-stdlib=libc++
ENTRIES := $(patsubst %/Makefile,%,$(filter-out scripts/Makefile,$(wildcard */Makefile)))

all:
	@for e in $(ENTRIES); do echo "== $$e"; $(MAKE) -s -C $$e || exit 1; done

clean:
	@for e in $(ENTRIES); do $(MAKE) -s -C $$e clean; done

check:
	@scripts/check_index.sh

.PHONY: all clean check
