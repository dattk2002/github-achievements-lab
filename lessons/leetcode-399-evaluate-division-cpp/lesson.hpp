#pragma once
#include <cmath>
#include <cstddef>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace lab {
class Solution {
public:
    std::vector<double> calcEquation(std::vector<std::vector<std::string>>& equations,
                                     std::vector<double>& values,
                                     std::vector<std::vector<std::string>>& queries) {
        using Edge = std::pair<std::string,long double>;
        std::unordered_map<std::string,std::vector<Edge>> graph;
        for (std::size_t i = 0; i < equations.size(); ++i) {
            // Add inverse edges by negating logs, without forming 1/value.
            const long double weight = std::log(static_cast<long double>(values[i]));
            graph[equations[i][0]].emplace_back(equations[i][1],weight);
            graph[equations[i][1]].emplace_back(equations[i][0],-weight);
        }
        std::vector<double> answers;
        answers.reserve(queries.size());
        for (const auto& query : queries) {
            const auto& source = query[0];
            const auto& target = query[1];
            if (graph.find(source) == graph.end() || graph.find(target) == graph.end()) {
                answers.push_back(-1.0);
                continue;
            }
            std::queue<Edge> pending;
            std::unordered_set<std::string> seen{source};
            pending.emplace(source,0.0L);
            double answer = -1.0;
            while (!pending.empty()) {
                const auto current = pending.front();
                pending.pop();
                if (current.first == target) {
                    answer = static_cast<double>(std::exp(current.second));
                    break;
                }
                for (const auto& edge : graph.at(current.first))
                    if (seen.insert(edge.first).second)
                        pending.emplace(edge.first,current.second+edge.second);
            }
            answers.push_back(answer);
        }
        return answers;
    }
};
}  // namespace lab
