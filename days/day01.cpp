#include "aoc.hpp"
#include <unordered_map>
#include <algorithm>
#include <vector>

AocResult part1([[maybe_unused]] std::istream &input) {
    std::unordered_map<int, int> counts;
    int id;

    while (input >> id) {
        counts[id]++;
    }

    std::vector<std::pair<int, int>> list(counts.begin(), counts.end());
    std::partial_sort(list.begin(), list.end(), list.end(), [](const auto &a, const auto &b) {
        return a.second > b.second;
    });

    return list[0].first * list[1].first * list[2].first;
}

AocResult part2([[maybe_unused]] std::istream &input) {
    std::unordered_map<int, int> counts;
    int id;

    while (input >> id) {
        counts[id]++;
    }

    std::vector<std::pair<int, int>> list(counts.begin(), counts.end());
    std::partial_sort(list.begin(), list.end(), list.end(), [](const auto &a, const auto &b) {
        return a.second < b.second;
    });

    return list[0].first * list[1].first * list[2].first;
}
