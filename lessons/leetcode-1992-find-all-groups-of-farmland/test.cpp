#include "lesson.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace lab {
using Matrix = std::vector<std::vector<int>>;

void check(const char* name, Matrix land, Matrix expected) {
    auto actual = Solution{}.findFarmland(land);
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    if (actual != expected) {
        std::cerr << "Incorrect farmland coordinates for " << name << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void runTests() {
    check("forest", {{0, 0, 0}, {0, 0, 0}}, {});
    check("one hectare", {{1}}, {{0, 0, 0, 0}});
    check("one row", {{1, 1, 0, 1, 1, 1}}, {{0, 0, 0, 1}, {0, 3, 0, 5}});
    check("one column", {{0}, {1}, {1}, {0}, {1}}, {{1, 0, 2, 0}, {4, 0, 4, 0}});
    check("diagonal contact",
          {{0, 1, 1, 1, 0, 1},
           {0, 1, 1, 1, 0, 1},
           {1, 0, 0, 0, 1, 0},
           {1, 0, 0, 0, 1, 0}},
          {{2, 4, 3, 4}, {0, 1, 1, 3}, {2, 0, 3, 0}, {0, 5, 1, 5}});
    check("maximum rectangle", Matrix(300, std::vector<int>(300, 1)), {{0, 0, 299, 299}});

    Matrix board(300, std::vector<int>(300));
    Matrix singles;
    for (int r = 0; r < 300; ++r) {
        for (int c = r % 2; c < 300; c += 2) {
            board[r][c] = 1;
            singles.push_back({r, c, r, c});
        }
    }
    check("checkerboard", board, singles);
}
}  // namespace lab

int main() {
    lab::runTests();
    std::cout << "LC1992 tests passed\n";
}
