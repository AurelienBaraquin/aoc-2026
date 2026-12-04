#include "aoc.hpp"
#include <string>

namespace {
    std::size_t min_instructions(const std::string &s) {
        const std::size_t n = s.size();

        for (std::size_t L = 1; L <= n; ++L) {
            bool possible = true;

            for (std::size_t r = 0; r < L; ++r) {
                char expected = '?';

                for (std::size_t i = r; i < n; i += L) {
                    if (s[i] != '?') {
                        if (expected == '?') {
                            expected = s[i];
                        } else if (s[i] != expected) {
                            possible = false;
                            break;
                        }
                    }
                }
                if (!possible) break;
            }

            if (possible) return L;
        }
        return n;
    }
}

AocResult part1(std::istream &input) {
    std::string line;
    std::size_t total = 0;

    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        total += min_instructions(line);
    }

    return total;
}

AocResult part2(std::istream &input) {
    std::string line;
    std::string giant_barcode;

    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        giant_barcode += line;
    }

    if (giant_barcode.empty()) return 0;

    return min_instructions(giant_barcode);
}
