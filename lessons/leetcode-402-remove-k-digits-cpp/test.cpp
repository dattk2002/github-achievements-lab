#include "lesson.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
std::string canonical(std::string text) {
    while (text.size() > 1 && text.front() == '0') text.erase(text.begin());
    return text.empty() ? "0" : text;
}
// Enumerate all retained-position subsets of exactly n-k digits.
std::string oracle(const std::string& num, int k) {
    std::string best;
    for (unsigned mask = 0; mask < (1u << num.size()); ++mask) {
        unsigned bits = mask; int count = 0;
        while (bits) { count += static_cast<int>(bits&1u); bits >>= 1; }
        if (count != static_cast<int>(num.size())-k) continue;
        std::string candidate;
        for (std::size_t i = 0; i < num.size(); ++i) if (mask & (1u<<i)) candidate += num[i];
        candidate = canonical(candidate);
        if (best.empty() || candidate.size() < best.size() ||
            (candidate.size() == best.size() && candidate < best)) best = candidate;
    }
    return best;
}
void check(const std::string& num, int k, const std::string& expected) {
    require(lab::Solution{}.removeKdigits(num,k) == expected, "minimum number differs from retained-subset oracle");
}
int main() {
    check("7650281",3,"281"); check("11111",3,"11"); check("24689",2,"246");
    check("100200",1,"200"); check("9",1,"0"); check("2001",4,"0"); check("0",1,"0");
    const char alphabet[]{'0','1','2','9'};
    unsigned configurations = 4, checked = 1;
    for (int n = 1; n <= 6; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto digits = code; std::string num;
            for (int i = 0; i < n; ++i) { num += alphabet[digits%4]; digits /= 4; }
            if (num.front() == '0') continue;
            for (int k = 1; k <= n; ++k) { check(num,k,oracle(num,k)); ++checked; }
        }
        configurations *= 4;
    }
    check("1"+std::string(99999,'0'),1,"0");
    check(std::string(100000,'9'),50000,std::string(50000,'9'));
    check(std::string(50000,'2')+std::string(50000,'1'),50000,std::string(50000,'1'));
    std::string repeated;
    for (int i = 0; i < 10000; ++i) repeated += "9876543210";
    check(repeated,99999,"0");
    std::cout << "LC402: " << checked << " exhaustive num/k pairs and boundaries passed\n";
}
