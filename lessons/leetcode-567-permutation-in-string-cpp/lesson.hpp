#pragma once
#include <array>
#include <cstddef>
#include <string>

namespace lab {
class Solution {
public:
    bool checkInclusion(std::string s1, std::string s2) {
        if (s1.size() > s2.size()) return false;
        std::array<int,26> target{}, window{};
        for (char letter : s1) ++target[letter-'a'];
        for (std::size_t right = 0; right < s2.size(); ++right) {
            ++window[s2[right]-'a'];
            if (right >= s1.size()) --window[s2[right-s1.size()]-'a'];
            if (right+1 >= s1.size() && window == target) return true;
        }
        return false;
    }
};
}  // namespace lab
