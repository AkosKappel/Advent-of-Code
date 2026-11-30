# Advent of Code 2015 in C. Run `make help` for the targets.

CC := gcc
CFLAGS := -std=c2x -O2 -Wall -Wextra -Wpedantic -Werror
# Tests also run with the address and undefined-behaviour sanitizers.
TEST_CFLAGS := -std=c2x -O1 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -DTEST

# Shared code every day is linked with.
LIB := src/aoc.c src/md5.c
DAYS := $(sort $(patsubst src/%.c,%,$(wildcard src/[0-9][0-9].c)))
# DAY=5 and DAY=05 both work.
D = $(shell printf %02d $(DAY))
N = $(shell expr $(D) + 0)

# aoc-cli reads the session cookie from ADVENT_OF_CODE_SESSION.
export ADVENT_OF_CODE_SESSION ?= $(ADVENT_OF_CODE_SESSION_COOKIE)

.PHONY: help scaffold download solve submit test fmt fmt-check clean
.SECONDARY:

help:
	@echo "make scaffold DAY=5         create src/05.c and download the input and puzzle"
	@echo "make download DAY=5         download the input and puzzle again"
	@echo "make solve DAY=5            run both parts on the input"
	@echo "make submit DAY=5 PART=1    run the day and submit that part's answer"
	@echo "make test [DAY=5]           run the tests of one day or every day"
	@echo "make test EXAMPLES=1        run only the example tests, as CI does"
	@echo "make fmt / make fmt-check   format the code / check its formatting"

build:
	@mkdir -p build

build/%: src/%.c $(LIB) src/*.h | build
	$(CC) $(CFLAGS) -o $@ $< $(LIB)

build/%-test: src/%.c $(LIB) src/*.h | build
	$(CC) $(TEST_CFLAGS) -o $@ $< $(LIB)

build/%-examples: src/%.c $(LIB) src/*.h | build
	$(CC) $(TEST_CFLAGS) -DEXAMPLES_ONLY -o $@ $< $(LIB)

scaffold:
	@test ! -e src/$(D).c || (echo "src/$(D).c already exists" && exit 1)
	@if [ $(N) -eq 25 ]; then t=src/template_last_day.c; else t=src/template.c; fi; \
		sed 's/DAY_NUMBER/$(N)/' $$t > src/$(D).c
	@touch data/examples/$(D).txt
	@echo "Created src/$(D).c"
	@$(MAKE) --no-print-directory download DAY=$(D)

download:
	aoc download -q -o -y 2015 -d $(N) -i data/inputs/$(D).txt -p data/puzzles/$(D).md

solve: build/$(D)
	@./build/$(D)

submit: build/$(D)
	@answer=$$(./build/$(D) | sed -n 's/^Part $(PART): \([^ ]*\).*/\1/p'); \
		test -n "$$answer" -a "$$answer" != unsolved || (echo "Part $(PART) is unsolved" && exit 1); \
		echo "Submitting $$answer"; \
		aoc submit -q -y 2015 -d $(N) $(PART) "$$answer"

# EXAMPLES=1 skips the checks on the puzzle input, which are slow on some days.
KIND := $(if $(EXAMPLES),examples,test)
TEST_DAYS := $(if $(DAY),$(D),$(DAYS))

test: $(TEST_DAYS:%=build/%-$(KIND))
	@for day in $(TEST_DAYS); do ./build/$$day-$(KIND) || exit 1; done

fmt:
	clang-format -i src/*.c src/*.h

fmt-check:
	clang-format --dry-run --Werror src/*.c src/*.h

clean:
	rm -rf build
