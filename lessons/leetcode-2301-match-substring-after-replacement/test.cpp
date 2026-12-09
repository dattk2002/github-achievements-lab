#include "lesson.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace lab {
namespace {

void check(const char* name, const std::string& s, const std::string& sub,
           std::vector<std::vector<char>> mappings, bool expected) {
    const bool actual = Solution{}.matchReplacement(s, sub, mappings);
    if (actual != expected) {
        std::cerr << name << ": expected " << std::boolalpha << expected
                  << ", got " << actual << '\n';
        std::exit(EXIT_FAILURE);
    }
}

}  // namespace

void run_tests() {
    check("minimum lengths and no mappings", "Q", "Q", {}, true);
    check("case-sensitive mismatch", "q", "Q", {}, false);
    // The final window is 7kx. Each k can independently stay or change.
    check("last window mixes kept and replaced occurrences", "XX7kx", "kkk",
          {{'k', '7'}, {'k', 'x'}}, true);
    check("a mapping cannot be reversed", "b", "4", {{'b', '4'}}, false);
    check("a single position cannot follow two mappings", "9", "g",
          {{'g', 'h'}, {'h', '9'}}, false);
    check("characters separated by a gap do not match", "uXu", "uu", {}, false);
    // The first two windows fail at their second character. The third is pq.
    check("restart after overlapping partial matches", "pppq", "pq", {}, true);

    const std::string longest_target(5000, 'Z');
    const std::string longest_pattern(5000, 'a');
    std::vector<std::vector<char>> many_mappings;
    const std::string alphabet =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (char from : alphabet) {
        for (char to : alphabet) {
            if (from != to && many_mappings.size() < 999) {
                many_mappings.push_back({from, to});
            }
        }
    }
    // The first 999 pairs come from digits and uppercase letters.
    many_mappings.push_back({'a', 'Z'});
    check("maximum lengths and mapping count", longest_target, longest_pattern,
          many_mappings, true);
    check("late mismatch in every window", longest_target,
          std::string(2499, 'Z') + 'a', {}, false);
}

}  // namespace lab

int main() {
    lab::run_tests();
}
