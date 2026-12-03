#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
int oracle(const std::vector<int>& values) {
    if (std::is_sorted(values.begin(),values.end())) return 0;
    for (std::size_t length = 1; length <= values.size(); ++length)
        for (std::size_t begin = 0; begin+length <= values.size(); ++begin) {
            auto copy = values; std::sort(copy.begin()+begin,copy.begin()+begin+length);
            if (std::is_sorted(copy.begin(),copy.end())) return static_cast<int>(length);
        }
    return static_cast<int>(values.size());
}
void check(std::vector<int> values, int expected) {
    const auto before = values;
    require(lab::Solution{}.findUnsortedSubarray(values) == expected, "shortest segment differs from sorting-each-segment oracle");
    require(values == before, "array changed");
}
int main() {
    check({1,5,3,3,7},3); check({1},0); check({2,2,2},0); check({2,1},2);
    unsigned configurations = 3, checked = 0;
    for (int n = 1; n <= 7; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::vector<int> values(n);
            for (int& value : values) { value = static_cast<int>(digits%3)-1; digits /= 3; }
            check(values,oracle(values)); ++checked;
        }
        configurations *= 3;
    }
    std::mt19937 random(581);
    for (int trial = 0; trial < 500; ++trial) {
        std::vector<int> values(1+random()%10);
        for (int& value : values) value = static_cast<int>(random()%200001)-100000;
        check(values,oracle(values));
    }
    std::vector<int> large(10000); std::iota(large.begin(),large.end(),-5000);
    check(large,0); std::swap(large[4999],large[5000]); check(large,2);
    std::swap(large[4999],large[5000]); std::reverse(large.begin()+1000,large.begin()+9000); check(large,8000);
    std::sort(large.begin(),large.end()); std::reverse(large.begin(),large.end()); check(large,10000);
    check({-100000,100000,-100000,100000},2);
    std::cout << "LC581: " << checked << " exhaustive arrays, 500 random and boundaries passed\n";
}
