#include "lesson.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace lab {
namespace {
void check(const std::string& input, const std::string& expected) {
    const std::string actual = Solution{}.replaceDigits(input);
    if (actual != expected) {
        std::cerr << "replaceDigits(\"" << input << "\"): expected \""
                  << expected << "\", got \"" << actual << "\"\n";
        std::exit(EXIT_FAILURE);
    }
}
}  // namespace

void run_tests() {
    check("r", "r");
    check("z0", "zz");
    check("k9w", "ktw");
    check("m3q0y1", "mpqqyz");

    std::string input;
    std::string expected;
    for (int pair = 0; pair < 50; ++pair) {
        input += "q9";
        expected += "qz";
    }
    check(input, expected);
    std::cout << "replaceDigits: 5 cases passed\n";
}
}  // namespace lab

int main() {
    lab::run_tests();
}
