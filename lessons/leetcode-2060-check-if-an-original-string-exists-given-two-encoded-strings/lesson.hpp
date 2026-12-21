#pragma once

#include <bitset>
#include <cstddef>
#include <string>
#include <vector>

namespace lab {

class Solution {
    static bool digit(char c) {
        return c >= '1' && c <= '9';
    }

public:
    bool possiblyEquals(std::string s1, std::string s2) {
        constexpr int limit = 999;
        const std::size_t width = s2.size() + 1;
        std::vector<std::bitset<2 * limit + 1>> failed((s1.size() + 1) * width);

        // Positive gap means s1 has unmatched wildcard positions.
        auto match = [&](auto&& self, std::size_t i, std::size_t j, int gap) -> bool {
            if (i == s1.size() && j == s2.size()) {
                return gap == 0;
            }
            auto& seen = failed[i * width + j];
            if (seen[gap + limit]) {
                return false;
            }

            // Only the shorter side may extend its prefix while a gap remains.
            if (gap <= 0) {
                int value = 0;
                for (std::size_t k = i; k < s1.size() && digit(s1[k]); ++k) {
                    value = value * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, gap + value)) {
                        return true;
                    }
                }
            }
            if (gap >= 0) {
                int value = 0;
                for (std::size_t k = j; k < s2.size() && digit(s2[k]); ++k) {
                    value = value * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, gap - value)) {
                        return true;
                    }
                }
            }

            const bool left = i < s1.size() && !digit(s1[i]);
            const bool right = j < s2.size() && !digit(s2[j]);
            if (gap < 0 && left && self(self, i + 1, j, gap + 1)) {
                return true;
            }
            if (gap > 0 && right && self(self, i, j + 1, gap - 1)) {
                return true;
            }
            if (gap == 0 && left && right && s1[i] == s2[j]
                && self(self, i + 1, j + 1, 0)) {
                return true;
            }

            seen.set(gap + limit);
            return false;
        };
        return match(match, 0, 0, 0);
    }
};

}  // namespace lab
