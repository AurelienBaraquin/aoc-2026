#include <chrono>
#include <cstdlib>
#include <dlfcn.h>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>

#include "aoc.hpp"

#ifdef __APPLE__
constexpr std::string_view LIB_EXT = "dylib";
#else
constexpr std::string_view LIB_EXT = "so";
#endif

static std::optional<std::string> read_file(const std::string &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return std::nullopt;

    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

static void run_part(void *handle, const char *func_name, const std::string &input) {
    auto fn = reinterpret_cast<PartFunc>(dlsym(handle, func_name));
    if (!fn) {
        std::cout << std::format("  {:<6} : [Non implémentée]\n", func_name);
        return;
    }

    // Un flux neuf par partie : chacune relit l'input depuis le début.
    std::istringstream stream(input);

    const auto start = std::chrono::steady_clock::now();
    const AocResult res = fn(stream);
    const std::chrono::duration<double, std::micro> elapsed = std::chrono::steady_clock::now() - start;

    std::cout << std::format("  {:<6} : {:<20} ({:.2f} µs)\n", func_name, res.value, elapsed.count());
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << std::format("Usage: {} <jour> [--test] [--part 1|2]\n", argv[0]);
        return 1;
    }

    const int day = std::atoi(argv[1]);
    bool is_test = false;
    int target_part = 0;

    for (int i = 2; i < argc; i++) {
        const std::string_view arg = argv[i];
        if (arg == "--test") is_test = true;
        else if (arg == "--part" && i + 1 < argc) target_part = std::atoi(argv[++i]);
    }

    const std::string lib_path = std::format("./build/day{:02}.{}", day, LIB_EXT);

    void *handle = dlopen(lib_path.c_str(), RTLD_NOW);
    if (!handle) {
        std::cerr << std::format("Erreur chargement plugin ({}) : {}\n", lib_path, dlerror());
        return 1;
    }

    const std::string input_path = std::format("inputs/day{:02}{}.txt", day, is_test ? "_test" : "");

    const auto input = read_file(input_path);
    if (!input) {
        std::cerr << std::format("Impossible de lire l'input : {}\n", input_path);
        dlclose(handle);
        return 1;
    }

    std::cout << std::format("=== Jour {:02} ({}) ===\n", day, is_test ? "TEST" : "PROD");
    if (target_part == 0 || target_part == 1) run_part(handle, "part1", *input);
    if (target_part == 0 || target_part == 2) run_part(handle, "part2", *input);

    dlclose(handle);
    return 0;
}
