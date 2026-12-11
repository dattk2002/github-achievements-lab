#pragma once

#include <algorithm>
#include <cstddef>
#include <string>

namespace lab {

class Solution {
public:
    bool canMakeSubsequence(std::string s, std::string t) {
        if (s.size() > t.size()) {
            return false;
        }

        std::size_t exact = 0;
        std::size_t one_allowed = 0;
        for (char letter : t) {
            if (s[one_allowed] == letter) {
                ++one_allowed;
            }
            // Use the old exact state so this letter is consumed only once.
            one_allowed = std::max(one_allowed, exact + 1);
            if (s[exact] == letter) {
                ++exact;
            }
            if (one_allowed == s.size()) {
                return true;
            }
        }
        return false;
    }
};

}  // namespace lab
