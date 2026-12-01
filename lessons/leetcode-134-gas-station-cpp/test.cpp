#include "lesson.hpp"
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
std::vector<int> starts(const std::vector<int>& gas, const std::vector<int>& cost) {
    const int n = static_cast<int>(gas.size()); std::vector<int> valid;
    for (int begin = 0; begin < n; ++begin) {
        long long tank = 0; bool success = true;
        for (int step = 0; step < n; ++step) {
            const int i = (begin+step)%n; tank += gas[i]; tank -= cost[i];
            if (tank < 0) { success = false; break; }
        }
        if (success) valid.push_back(begin);
    }
    return valid;
}
void check(std::vector<int> gas, std::vector<int> cost, int expected) {
    const auto original_gas = gas, original_cost = cost;
    require(lab::Solution{}.canCompleteCircuit(gas,cost) == expected,
            "circuit start differs from full-lap oracle");
    require(gas == original_gas && cost == original_cost, "circuit input changed");
}
int main() {
    check({1,5,2,1},{3,1,3,2},1); check({1,2},{2,2},-1);
    check({0},{0},0); check({3},{2},0); check({1},{2},-1);
    unsigned checked = 0, skipped = 0, configurations = 9;
    for (int n = 1; n <= 5; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> gas(n), cost(n);
            for (int i = 0; i < n; ++i) {
                const auto pair = digits%9; digits /= 9;
                gas[i] = static_cast<int>(pair/3); cost[i] = static_cast<int>(pair%3);
            }
            const auto valid = starts(gas,cost);
            if (valid.size() > 1) { ++skipped; continue; } // Honor source uniqueness guarantee.
            check(gas,cost,valid.empty() ? -1 : valid.front()); ++checked;
        }
        configurations *= 9;
    }
    std::mt19937 random(134); unsigned random_checked = 0;
    for (int trial = 0; trial < 2000; ++trial) {
        const int n = 1+static_cast<int>(random()%20);
        std::vector<int> gas(n), cost(n);
        for (int i = 0; i < n; ++i) { gas[i] = static_cast<int>(random()%10001); cost[i] = static_cast<int>(random()%10001); }
        const auto valid = starts(gas,cost);
        if (valid.size() > 1) continue;
        check(gas,cost,valid.empty() ? -1 : valid.front()); ++random_checked;
    }
    std::vector<int> gas(100000,10000), cost(100000,10000);
    gas[99998] = 0; cost[99999] = 0; check(gas,cost,99999);
    check(std::vector<int>(100000,0),std::vector<int>(100000,10000),-1);
    gas.assign(100000,0); cost.assign(100000,0); gas[0] = 10000; cost.back() = 10000; check(gas,cost,0);
    std::cout << "LC134: " << checked << " exhaustive valid-domain cases, " << skipped
              << " multi-start cases excluded, " << random_checked << " random and boundaries passed\n";
}
