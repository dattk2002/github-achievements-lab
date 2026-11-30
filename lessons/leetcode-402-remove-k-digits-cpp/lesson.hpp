#pragma once
#include <cstddef>
#include <string>

namespace lab {
class Solution {
public:
    std::string removeKdigits(std::string num, int k) {
        std::string stack;
        stack.reserve(num.size());
        for (char digit : num) {
            while (k > 0 && !stack.empty() && stack.back() > digit) {
                stack.pop_back();
                --k;
            }
            stack += digit;
        }
        stack.resize(stack.size() - static_cast<std::size_t>(k));
        const auto first = stack.find_first_not_of('0');
        return first == std::string::npos ? "0" : stack.substr(first);
    }
};
}  // namespace lab
