#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <utility>

struct AocResult {
    std::string value;

    AocResult(std::integral auto n) : value(std::to_string(n)) {}
    AocResult(std::string s) : value(std::move(s)) {}
    AocResult(const char *s) : value(s) {}
};

#ifdef __clang__
#pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
#endif

extern "C" {
AocResult part1(std::istream &input);
AocResult part2(std::istream &input);
}

using PartFunc = decltype(&part1);
