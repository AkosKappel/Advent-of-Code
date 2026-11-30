# Advent of Code 2016 in C++. Run `make help` for the targets.

# CXX comes from the environment (CI sets it), else make's default g++.
CXXFLAGS := -std=c++23 -O2 -Wall -Wextra -Wpedantic -Werror
# Tests also run with the address and undefined-behaviour sanitizers.
TEST_CXXFLAGS := -std=c++23 -O1 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -DTEST

# Shared code every day is linked with.
LIB := src/aoc.cpp
DAYS := $(sort $(patsubst src/%.cpp,%,$(wildcard src/[0-9][0-9].cpp)))
# DAY=5 and DAY=05 both work.
D = $(shell printf %02d $(DAY))
N = $(shell expr $(D) + 0)

# aoc-cli reads the session cookie from ADVENT_OF_CODE_SESSION.
export ADVENT_OF_CODE_SESSION ?= $(ADVENT_OF_CODE_SESSION_COOKIE)

.PHONY: help scaffold download solve submit test fmt fmt-check clean
.SECONDARY:

help:
	@echo "make scaffold DAY=5         create src/05.cpp and download the input and puzzle"
	@echo "make download DAY=5         download the input and puzzle again"
	@echo "make solve DAY=5            run both parts on the input"
	@echo "make submit DAY=5 PART=1    run the day and submit that part's answer"
	@echo "make test [DAY=5]           run the tests of one day or every day"
	@echo "make test EXAMPLES=1        run only the example tests, as CI does"
	@echo "make fmt / make fmt-check   format the code / check its formatting"

build:
	@mkdir -p build

# The shared code is compiled once per set of flags and linked into every day.
build/aoc.o: $(LIB) src/*.hpp | build
	$(CXX) $(CXXFLAGS) -c -o $@ $(LIB)

build/aoc-test.o: $(LIB) src/*.hpp | build
	$(CXX) $(TEST_CXXFLAGS) -c -o $@ $(LIB)

build/%: src/%.cpp build/aoc.o src/*.hpp | build
	$(CXX) $(CXXFLAGS) -o $@ $< build/aoc.o

build/%-test: src/%.cpp build/aoc-test.o src/*.hpp | build
	$(CXX) $(TEST_CXXFLAGS) -o $@ $< build/aoc-test.o

build/%-examples: src/%.cpp build/aoc-test.o src/*.hpp | build
	$(CXX) $(TEST_CXXFLAGS) -DEXAMPLES_ONLY -o $@ $< build/aoc-test.o

scaffold:
	@test ! -e src/$(D).cpp || (echo "src/$(D).cpp already exists" && exit 1)
	@if [ $(N) -eq 25 ]; then t=src/template_last_day.cpp; else t=src/template.cpp; fi; \
		sed 's/DAY_NUMBER/$(N)/' $$t > src/$(D).cpp
	@mkdir -p data/examples data/inputs
	@touch data/examples/$(D).txt
	@echo "Created src/$(D).cpp"
	@$(MAKE) --no-print-directory download DAY=$(D)

download:
	aoc download -q -o -y 2016 -d $(N) -i data/inputs/$(D).txt -p data/puzzles/$(D).md

solve: build/$(D)
	@./build/$(D)

submit: build/$(D)
	@answer=$$(./build/$(D) | sed -n 's/^Part $(PART): \([^ ]*\).*/\1/p'); \
		test -n "$$answer" -a "$$answer" != unsolved || (echo "Part $(PART) is unsolved" && exit 1); \
		echo "Submitting $$answer"; \
		aoc submit -q -y 2016 -d $(N) $(PART) "$$answer"

# EXAMPLES=1 skips the checks on the puzzle input, which are slow on some days.
KIND := $(if $(EXAMPLES),examples,test)
TEST_DAYS := $(if $(DAY),$(D),$(DAYS))

test: $(TEST_DAYS:%=build/%-$(KIND))
	@for day in $(TEST_DAYS); do ./build/$$day-$(KIND) || exit 1; done

fmt:
	clang-format -i src/*.cpp src/*.hpp

fmt-check:
	clang-format --dry-run --Werror src/*.cpp src/*.hpp

clean:
	rm -rf build
