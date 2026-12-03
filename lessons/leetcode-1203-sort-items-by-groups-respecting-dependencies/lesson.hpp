#pragma once
#include <queue>
#include <vector>

namespace lab {
class Solution {
    static std::vector<int> topologicalOrder(const std::vector<std::vector<int>>& edges,
                                             std::vector<int> indegree) {
        std::queue<int> ready;
        for (int node = 0; node < static_cast<int>(edges.size()); ++node)
            if (indegree[node] == 0) ready.push(node);
        std::vector<int> order;
        order.reserve(edges.size());
        while (!ready.empty()) {
            const int node = ready.front();
            ready.pop();
            order.push_back(node);
            for (int next : edges[node])
                if (--indegree[next] == 0) ready.push(next);
        }
        return order;
    }
public:
    std::vector<int> sortItems(int n, int m, std::vector<int>& group,
                               std::vector<std::vector<int>>& beforeItems) {
        auto assigned = group;
        int groupCount = m;
        for (int& id : assigned)
            if (id == -1) id = groupCount++;
        std::vector<std::vector<int>> itemEdges(n), groupEdges(groupCount);
        std::vector<int> itemIndegree(n, 0), groupIndegree(groupCount, 0);
        for (int item = 0; item < n; ++item) {
            for (int previous : beforeItems[item]) {
                itemEdges[previous].push_back(item);
                ++itemIndegree[item];
                if (assigned[previous] != assigned[item]) {
                    // Keep the same multiplicity in adjacency and indegree.
                    groupEdges[assigned[previous]].push_back(assigned[item]);
                    ++groupIndegree[assigned[item]];
                }
            }
        }
        const auto itemOrder = topologicalOrder(itemEdges, itemIndegree);
        const auto groupOrder = topologicalOrder(groupEdges, groupIndegree);
        if (static_cast<int>(itemOrder.size()) != n ||
            static_cast<int>(groupOrder.size()) != groupCount) return {};
        std::vector<std::vector<int>> buckets(groupCount);
        for (int item : itemOrder) buckets[assigned[item]].push_back(item);
        std::vector<int> result;
        result.reserve(n);
        for (int id : groupOrder)
            result.insert(result.end(), buckets[id].begin(), buckets[id].end());
        return result;
    }
};
} // namespace lab
