#include "aoc.hpp"
#include <vector>
#include <string>

AocResult part1(std::istream &input) {
    std::vector<std::string> grille;
    std::string ligne;

    while (std::getline(input, ligne)) {
        if (!ligne.empty()) {
            grille.push_back(ligne);
        }
    }

    int hauteur = static_cast<int>(grille.size());
    int largeur = static_cast<int>(grille[0].size());
    long long carres = 0;

    for (int r = 0; r < hauteur; ++r) {
        for (int c = 0; c < largeur; ++c) {
            if (grille[r][c] != '#') {
                continue;
            }

            for (int d = 1; r + d < hauteur && c + d < largeur; ++d) {
                if (grille[r][c + d] == '#' &&
                    grille[r + d][c] == '#' &&
                    grille[r + d][c + d] == '#') {
                    ++carres;
                }
            }
        }
    }

    return carres;
}

AocResult part2(std::istream &input) {
    std::vector<std::string> grille;
    std::string ligne;

    while (std::getline(input, ligne)) {
        if (!ligne.empty()) {
            grille.push_back(ligne);
        }
    }

    int hauteur = static_cast<int>(grille.size());
    int largeur = static_cast<int>(grille[0].size());

    std::vector<std::pair<int, int>> arbres;
    for (int r = 0; r < hauteur; ++r) {
        for (int c = 0; c < largeur; ++c) {
            if (grille[r][c] == '#') {
                arbres.emplace_back(r, c);
            }
        }
    }

    auto est_arbre = [&](int r, int c) {
        return r >= 0 && r < hauteur && c >= 0 && c < largeur && grille[r][c] == '#';
    };

    long long carres = 0;
    int n = static_cast<int>(arbres.size());

    for (int i = 0; i < n; ++i) {
        auto [r1, c1] = arbres[i];
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                continue;
            }
            auto [r2, c2] = arbres[j];

            int dr = r2 - r1;
            int dc = c2 - c1;

            int r3 = r2 - dc;
            int c3 = c2 + dr;
            int r4 = r1 - dc;
            int c4 = c1 + dr;

            if (est_arbre(r3, c3) && est_arbre(r4, c4)) {
                ++carres;
            }
        }
    }

    return carres / 4;
}
