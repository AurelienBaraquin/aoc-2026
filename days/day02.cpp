#include "aoc.hpp"
#include <iostream>

AocResult part1([[maybe_unused]] std::istream &input) {
    constexpr std::string_view COULEURS = "roygbv";

    char actual = 'r';
    char target;
    int traveled = 0;

    while (input >> target) {
        int dist = (COULEURS.find(target) - COULEURS.find(actual) + 6) % 6;
        if (dist == 0)
            dist = 6;
        traveled += dist;
        actual = target;
    }

    return traveled;
}

AocResult part2(std::istream &input) {
    constexpr std::string_view COULEURS = "roygbv";

    int stock[6] = {0};
    int nb_lettres = 0;
    char c;

    while (input >> c) {
        auto idx = COULEURS.find(c);
        if (idx != std::string_view::npos) {
            stock[idx]++;
            nb_lettres++;
        }
    }

    int actuel = 0;
    long long total = 0;

    for (int i = 0; i < nb_lettres; ++i) {
        for (int d = 6; d >= 1; --d) {
            int cible = (actuel + d) % 6;

            if (stock[cible] > 0) {
                stock[cible]--;
                total += d;
                actuel = cible;
                break;
            }
        }
    }

    return total;
}
