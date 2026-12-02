#include "lesson.hpp"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
void check(std::vector<int> values, int k) {
    const auto before = values; std::vector<int> expected(values.size());
    const auto shift = static_cast<std::size_t>(k)%values.size();
    for (std::size_t i = 0; i < before.size(); ++i) expected[(i+shift)%before.size()] = before[i];
    lab::Solution{}.rotate(values,k);
    require(values == expected, "right rotation differs from independent destination mapping");
}
int main() {
    check({4,9,2,7,1},2); check({9},100000);
    check({std::numeric_limits<int>::min(),0,std::numeric_limits<int>::max()},1);
    unsigned configurations = 3, checked = 0;
    for (int n = 1; n <= 8; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> values(n);
            for (int& value : values) { value = static_cast<int>(digits%3)-1; digits /= 3; }
            for (int k = 0; k <= 2*n+1; ++k) { check(values,k); ++checked; }
        }
        configurations *= 3;
    }
    std::mt19937 random(189);
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<int> values(1+random()%500);
        for (int& value : values) value = static_cast<int>(random()%2000000001)-1000000000;
        check(values,static_cast<int>(random()%100001));
    }
    std::vector<int> large(100000); std::iota(large.begin(),large.end(),-50000);
    for (int k : {0,1,50000,99999,100000}) check(large,k);
    large.pop_back(); check(large,100000);
    std::cout << "LC189: " << checked << " exhaustive array/shift pairs, 500 random and boundaries passed\n";
}
