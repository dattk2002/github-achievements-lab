#pragma once
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace lab {
class Solution {
public:
    std::vector<std::string> letterCombinations(std::string digits) {
        if (digits.empty()) return {};
        constexpr std::array<std::string_view,8> keypad{
            "abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"
        };
        std::vector<std::string> result;
        std::string path;
        path.reserve(digits.size());
        const auto visit = [&](auto&& self, std::size_t index) -> void {
            if (index == digits.size()) {
                result.push_back(path);
                return;
            }
            for (char letter : keypad[digits[index] - '2']) {
                path += letter;
                self(self, index + 1);
                path.pop_back();
            }
        };
        visit(visit, 0);
        return result;
    }
};
}  // namespace lab
