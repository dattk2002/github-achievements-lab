#include "lesson.hpp"
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
int oracle(const std::vector<int>& values) {
    int target = 0, count = 0;
    for (int value : values) target |= value;
    for (unsigned mask = 1; mask < (1u<<values.size()); ++mask) {
        int current = 0;
        for (std::size_t i = 0; i < values.size(); ++i) if (mask & (1u<<i)) current |= values[i];
        if (current == target) ++count;
    }
    return count;
}
void check(std::vector<int> values, int expected) {
    const auto before = values;
    require(lab::Solution{}.countMaxOrSubsets(values) == expected,
            "index-distinct nonempty subset count differs from bitmask oracle");
    require(values == before, "OR input changed");
}
int main() {
    check({5,1,4},5); check({1},1); check({65536,32768,65536},3);
    unsigned configurations = 3, checked = 0;
    for (int n = 1; n <= 8; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> values(n);
            for (int& value : values) { value = 1+static_cast<int>(digits%3); digits /= 3; }
            check(values,oracle(values)); ++checked;
        }
        configurations *= 3;
    }
    std::mt19937 random(2044);
    for (int trial = 0; trial < 300; ++trial) {
        std::vector<int> values(1+random()%16);
        for (int& value : values) value = 1+static_cast<int>(random()%100000);
        check(values,oracle(values));
    }
    check(std::vector<int>(16,100000),65535);
    std::vector<int> independent;
    for (int i = 0; i < 16; ++i) independent.push_back(1<<i);
    check(independent,1);
    std::cout << "LC2044: " << checked << " exhaustive arrays, 300 random and bit/count boundaries passed\n";
}
