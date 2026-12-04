CXX      = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -O3 -Iinclude
LDFLAGS  = -ldl

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    EXT = dylib
    SHARED_FLAGS = -dynamiclib -fPIC
else
    EXT = so
    SHARED_FLAGS = -shared -fPIC
endif

DAY_SRCS = $(wildcard days/day*.cpp)
DAY_LIBS = $(patsubst days/%.cpp, build/%.$(EXT), $(DAY_SRCS))

.PHONY: all clean new

all: aoc $(DAY_LIBS)

aoc: core/main.cpp include/aoc.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) core/main.cpp -o aoc $(LDFLAGS)

build/day%.$(EXT): days/day%.cpp include/aoc.hpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SHARED_FLAGS) $< -o $@

run%: all
	@./aoc $*

test%: all
	@./aoc $* --test

new:
	@mkdir -p days inputs
	@printf '#include "aoc.hpp"\n\nAocResult part1([[maybe_unused]] std::istream &input) {\n    return 0;\n}\n\nAocResult part2([[maybe_unused]] std::istream &input) {\n    return 0;\n}\n' > days/day$(d).cpp
	@touch inputs/day$(d).txt inputs/day$(d)_test.txt
	@echo "Jour $(d) initialisé (days/day$(d).cpp + inputs)."

clean:
	rm -rf build aoc
