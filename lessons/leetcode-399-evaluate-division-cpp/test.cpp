#include "lesson.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using Pairs = std::vector<std::vector<std::string>>;
void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
void check(lab::Solution& solution, Pairs equations, std::vector<double> values,
           Pairs queries, const std::vector<double>& expected) {
    const auto original_equations = equations, original_queries = queries;
    const auto original_values = values;
    const auto actual = solution.calcEquation(equations,values,queries);
    require(actual.size() == expected.size(), "query result count differs");
    for (std::size_t i = 0; i < actual.size(); ++i) {
        if (expected[i] < 0) require(actual[i] == -1.0, "undefined or disconnected query must return -1");
        else require(std::isfinite(actual[i]) && std::fabs(actual[i]-expected[i]) <= 1e-9*std::max(1.0,std::fabs(expected[i])),
                     "ratio differs from independent latent-potential oracle");
    }
    require(equations == original_equations && queries == original_queries && values == original_values,
            "equations, values or queries changed");
}
int main() {
    lab::Solution reused;
    check(reused,{{"ink","pen"},{"pen","box"},{"red","blue"}},{2.5,4,0.2},
          {{"ink","box"},{"box","ink"},{"ink","red"},{"ink","ink"},{"zz","zz"},{"red","blue"},{"blue","red"},{"pen","ink"}},
          {10,0.1,-1,1,-1,0.2,5,0.4});
    // Valid ratios can underflow mid-path even when the requested final ratio is 1.
    check(reused,{{"a","b"},{"b","c"},{"d","c"},{"e","d"}},
          {1e-200,1e-200,1e-200,1e-200},{{"a","e"},{"e","a"},{"b","d"}}, {1,1,1});
    const std::vector<std::string> nodes{"a","b2","cat","d4"}; unsigned checked = 0;
    for (unsigned graph = 1; graph < 64; ++graph) {
        for (unsigned profile = 0; profile < 256; ++profile) {
            auto digits = profile; double potential[4];
            for (double& p : potential) { p = static_cast<double>(1u<<(digits%4)); digits /= 4; }
            bool reach[4][4]{}; Pairs equations; std::vector<double> values; unsigned edge = 0;
            for (int i = 0; i < 4; ++i) {
                for (int j = i+1; j < 4; ++j,++edge) {
                    if (!(graph & (1u<<edge))) continue;
                    equations.push_back({nodes[i],nodes[j]}); values.push_back(potential[i]/potential[j]);
                    reach[i][j] = reach[j][i] = reach[i][i] = reach[j][j] = true;
                }
            }
            // Boolean transitive closure determines connectivity, not weighted BFS.
            for (int k = 0; k < 4; ++k)
                for (int i = 0; i < 4; ++i)
                    for (int j = 0; j < 4; ++j) reach[i][j] = reach[i][j] || (reach[i][k] && reach[k][j]);
            Pairs queries; std::vector<double> expected;
            for (int i = 0; i < 4; ++i)
                for (int j = 0; j < 4; ++j) {
                    queries.push_back({nodes[i],nodes[j]}); expected.push_back(reach[i][j] ? potential[i]/potential[j] : -1.0);
                }
            queries.insert(queries.end(),{{"zz","zz"},{"a","zz"},{"zz","a"},{"b2","b2"}});
            expected.insert(expected.end(),{-1,-1,-1,reach[1][1] ? 1.0 : -1.0});
            check(reused,equations,values,queries,expected); ++checked;
        }
    }
    Pairs chain; std::vector<double> values;
    for (int i = 0; i < 20; ++i) { chain.push_back({"v"+std::to_string(i),"v"+std::to_string(i+1)}); values.push_back(2.0); }
    check(reused,chain,values,{{"v0","v20"},{"v20","v0"},{"v10","v10"},{"v21","v21"}},
          {1048576,1.0/1048576,1,-1});
    std::cout << "LC399: " << checked << " exhaustive consistent graphs plus literal/chain cases passed\n";
}
