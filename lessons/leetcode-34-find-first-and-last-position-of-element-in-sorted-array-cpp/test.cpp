#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
void check(std::vector<int> values, int target) {
    const auto before = values;
    std::vector<int> expected{-1,-1};
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] == target) {
            if (expected[0] == -1) expected[0] = static_cast<int>(i);
            expected[1] = static_cast<int>(i);
        }
    }
    require(lab::Solution{}.searchRange(values,target) == expected, "duplicate boundaries differ from linear oracle");
    require(values == before, "sorted input changed");
}
int main() {
    check({-3,-3,0,4,4,4,9},4); check({},0); check({2},2); check({2},1);
    unsigned checked = 0; std::vector<int> values;
    std::function<void(int)> visit = [&](int minimum) {
        for (int target = -3; target <= 3; ++target) { check(values,target); ++checked; }
        if (values.size() == 10) return;
        for (int next = minimum; next <= 2; ++next) {
            values.push_back(next); visit(next); values.pop_back();
        }
    };
    visit(-2);
    std::mt19937 random(34);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<int> sample(random()%300);
        for (int& value : sample) value = static_cast<int>(random()%31)-15;
        std::sort(sample.begin(),sample.end()); check(sample,static_cast<int>(random()%41)-20);
    }
    for (int target : {6,7,8}) check(std::vector<int>(100000,7),target);
    check({-1000000000,-1000000000,0,1000000000,1000000000},-1000000000);
    check({-1000000000,-1000000000,0,1000000000,1000000000},1000000000);
    std::vector<int> grouped(100000);
    for (int i = 0; i < 100000; ++i) grouped[i] = i/10-5000;
    for (int target : {-5001,-5000,0,4999,5000}) check(grouped,target);
    std::cout << "LC34: " << checked << " exhaustive array/target pairs, 1000 random and boundaries passed\n";
}
