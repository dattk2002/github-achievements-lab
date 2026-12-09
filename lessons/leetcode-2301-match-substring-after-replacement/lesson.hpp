#pragma once

#include <array>
#include <cstddef>
#include <limits>
#include <string>
#include <vector>

namespace lab {

class Solution {
public:
    bool matchReplacement(std::string s, std::string sub,
                          std::vector<std::vector<char>>& mappings) {
        constexpr std::size_t byte_values =
            static_cast<std::size_t>(std::numeric_limits<unsigned char>::max()) + 1;
        std::array<std::array<bool, byte_values>, byte_values> allowed{};
        for (const auto& mapping : mappings) {
            allowed[static_cast<unsigned char>(mapping[0])]
                   [static_cast<unsigned char>(mapping[1])] = true;
        }

        for (std::size_t start = 0; start <= s.size() - sub.size(); ++start) {
            std::size_t offset = 0;
            for (; offset < sub.size(); ++offset) {
                const auto from = static_cast<unsigned char>(sub[offset]);
                const auto to = static_cast<unsigned char>(s[start + offset]);
                if (from != to && !allowed[from][to]) {
                    break;
                }
            }
            if (offset == sub.size()) {
                return true;
            }
        }
        return false;
    }
};

}  // namespace lab
