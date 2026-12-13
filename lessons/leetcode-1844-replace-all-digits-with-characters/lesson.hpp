#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace lab {
class Solution {
public:
    std::string replaceDigits(std::string s) {
        constexpr std::string_view alphabet = "abcdefghijklmnopqrstuvwxyz";
        for (std::size_t i = 1; i < s.size(); i += 2) {
            const std::size_t letter_index = alphabet.find(s[i - 1]);
            const int shift = s[i] - '0';
            s[i] = alphabet[letter_index + shift];
        }
        return s;
    }
};
}  // namespace lab
