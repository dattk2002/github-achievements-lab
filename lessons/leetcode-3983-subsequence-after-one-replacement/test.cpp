#include "lesson.hpp"

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace lab {
namespace {

void check(const std::string& s, const std::string& t, bool expected) {
    Solution solution;
    const bool actual = solution.canMakeSubsequence(s, t);
    if (actual != expected) {
        std::cerr << std::boolalpha << "canMakeSubsequence(\""
                  << s.substr(0, 24) << "\", \"" << t.substr(0, 24)
                  << "\") [lengths " << s.size() << ", " << t.size()
                  << "]: expected " << expected << ", got " << actual << '\n';
        std::exit(EXIT_FAILURE);
    }
}

bool brute_force(const std::string& s, const std::string& t) {
    // Enumerate every subsequence of the short target by its index mask.
    for (unsigned mask = 0; mask < (1u << t.size()); ++mask) {
        std::string candidate;
        for (std::size_t i = 0; i < t.size(); ++i) {
            if ((mask & (1u << i)) != 0) {
                candidate += t[i];
            }
        }
        if (candidate.size() != s.size()) {
            continue;
        }

        int differences = 0;
        for (std::size_t i = 0; i < s.size(); ++i) {
            differences += s[i] != candidate[i];
        }
        if (differences <= 1) {
            return true;
        }
    }
    return false;
}

}  // namespace

void run_tests() {
    check("az", "abz", true);
    check("z", "a", true);
    check("ab", "a", false);
    check("xb", "ab", true);
    check("axc", "abc", true);
    check("ax", "ab", true);
    check("abc", "zabc", true);
    check("ba", "ab", false);
    check("abc", "ac", false);
    check("ab", "ccab", true);

    const std::string longest(100000, 'a');
    check(longest, longest, true);
    check(longest, std::string(99999, 'a') + 'z', true);
    check(longest, std::string(99998, 'a') + "zz", false);
    check(longest, std::string(99999, 'a'), false);

    // Each level extends all strings of the previous length by 'a' and 'b'.
    std::vector<std::string> words{""};
    for (std::size_t i = 0; i < 31; ++i) {
        const std::string prefix = words[i];
        words.push_back(prefix + 'a');
        words.push_back(prefix + 'b');
    }
    for (std::size_t i = 1; i < words.size(); ++i) {
        for (std::size_t j = 1; j < words.size(); ++j) {
            check(words[i], words[j], brute_force(words[i], words[j]));
        }
    }
    std::cout << "canMakeSubsequence: 14 fixed cases and 3844 exhaustive cases passed\n";
}

}  // namespace lab

int main() { lab::run_tests(); }
