#pragma once
#include <algorithm>
#include <map>
#include <vector>

namespace lab {
class Solution {
public:
    int totalFruit(std::vector<int>& fruits) {
        std::map<int,int> counts;
        int left = 0, best = 0;
        for (int right = 0; right < static_cast<int>(fruits.size()); ++right) {
            ++counts[fruits[right]];
            while (counts.size() > 2) {
                auto item = counts.find(fruits[left]);
                if (--item->second == 0) counts.erase(item);
                ++left;
            }
            best = std::max(best,right-left+1);
        }
        return best;
    }
};
}  // namespace lab
