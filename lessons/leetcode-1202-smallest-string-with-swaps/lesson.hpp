#pragma once
#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

namespace lab {
class Solution {
public:
    std::string smallestStringWithSwaps(std::string s, std::vector<std::vector<int>>& pairs) {
        const int n = static_cast<int>(s.size());
        std::vector<int> parent(n), size(n,1);
        std::iota(parent.begin(),parent.end(),0);
        const auto find = [&](int node) {
            while (parent[node] != node) {
                parent[node] = parent[parent[node]];
                node = parent[node];
            }
            return node;
        };
        for (const auto& pair : pairs) {
            int a = find(pair[0]), b = find(pair[1]);
            if (a == b) continue;
            if (size[a] < size[b]) std::swap(a,b);
            parent[b] = a;
            size[a] += size[b];
        }
        std::vector<std::string> letters(n);
        for (int i = 0; i < n; ++i) letters[find(i)] += s[i];
        for (auto& group : letters) std::sort(group.rbegin(),group.rend());
        for (int i = 0; i < n; ++i) {
            auto& group = letters[find(i)];
            s[i] = group.back();
            group.pop_back();
        }
        return s;
    }
};
}  // namespace lab
