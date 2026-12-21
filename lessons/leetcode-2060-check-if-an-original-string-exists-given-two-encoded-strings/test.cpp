#include "lesson.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace lab {
namespace {

void check(Solution& solver, const std::string& a, const std::string& b, bool expected) {
    const bool actual = solver.possiblyEquals(a, b);
    if (actual != expected) {
        std::cerr << std::boolalpha << "possiblyEquals(" << a << ", " << b
                  << ") expected " << expected << ", got " << actual << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void run_tests() {
    Solution solver;
    check(solver, "a", "a", true);
    check(solver, "a", "b", false);
    check(solver, "1", "z", true);
    check(solver, "2", "z", false);
    check(solver, "2m1", "1x2", true);
    check(solver, "2m1", "1xn1", false);
    check(solver, "231", "6", true);
    check(solver, "231", "23", false);
    check(solver, "999", "998a", true);
    check(solver, "998a", "999", true);
    check(solver, "999", "998", false);
    check(solver, std::string(40, 'x'), "39x", true);
    check(solver, std::string(40, 'x'), "39y", false);

    std::string long_code;
    for (int i = 0; i < 10; ++i) {
        long_code += "999a";
    }
    check(solver, long_code, long_code, true);
    check(solver, long_code, long_code.substr(0, 39) + "b", false);

    // The four partitions of 231 give lengths 6, 24, 33 and 231.
    // Move the only 'm' through every position of each short literal input.
    for (int length = 1; length <= 40; ++length) {
        for (int pos = 0; pos < length; ++pos) {
            std::string literal(length, 'x');
            literal[pos] = 'm';
            const bool expected = (pos == 6 || pos == 24 || pos == 33)
                                  && length == pos + 3;
            check(solver, "231m2", literal, expected);
            check(solver, literal, "231m2", expected);
        }
    }
}

}  // namespace
}  // namespace lab

int main() {
    lab::run_tests();
}
