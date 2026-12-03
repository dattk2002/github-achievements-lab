#pragma once
#include <vector>

namespace lab {
class Solution {
public:
    bool validateStackSequences(std::vector<int>& pushed, std::vector<int>& popped) {
        std::vector<int> stack;
        stack.reserve(pushed.size());
        std::size_t next = 0;
        for (int value : pushed) {
            stack.push_back(value);
            while (!stack.empty() && next < popped.size() && stack.back() == popped[next]) {
                stack.pop_back();
                ++next;
            }
        }
        return next == popped.size();
    }
};
} // namespace lab
