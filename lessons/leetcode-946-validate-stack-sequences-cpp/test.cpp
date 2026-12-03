#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// Generate every legal push/pop schedule; collect its complete pop word.
std::set<std::vector<int>> legal_words(int n) {
    std::set<std::vector<int>> words; std::vector<int> stack, path;
    std::function<void(int)> visit = [&](int next) {
        if (path.size() == static_cast<std::size_t>(n)) { words.insert(path); return; }
        if (next < n) { stack.push_back(next); visit(next+1); stack.pop_back(); }
        if (!stack.empty()) {
            const int value = stack.back(); stack.pop_back(); path.push_back(value);
            visit(next); path.pop_back(); stack.push_back(value);
        }
    };
    visit(0); return words;
}
void check(lab::Solution& solution, std::vector<int> pushed, std::vector<int> popped, bool expected) {
    const auto before_push = pushed, before_pop = popped;
    require(solution.validateStackSequences(pushed,popped) == expected, "stack sequence differs from full schedule enumeration");
    require(pushed == before_push && popped == before_pop, "stack sequences changed");
}
int main() {
    lab::Solution reused;
    check(reused,{4,1,7,2},{1,2,7,4},true); check(reused,{4,1,7,2},{7,4,1,2},false);
    check(reused,{0,1000,13,42},{1000,0,42,13},true);
    std::vector<std::set<std::vector<int>>> words(8); unsigned checked = 0;
    for (int n = 1; n <= 7; ++n) {
        words[n] = legal_words(n); std::vector<int> pushed(n); std::iota(pushed.begin(),pushed.end(),0); auto popped = pushed;
        do { check(reused,pushed,popped,words[n].count(popped) != 0); ++checked; } while (std::next_permutation(popped.begin(),popped.end()));
    }
    std::mt19937 random(946);
    for (int trial = 0; trial < 500; ++trial) {
        const int n = 1+static_cast<int>(random()%7); std::vector<int> pushed(1001); std::iota(pushed.begin(),pushed.end(),0);
        std::shuffle(pushed.begin(),pushed.end(),random); pushed.resize(n); auto popped = pushed;
        std::shuffle(popped.begin(),popped.end(),random); std::vector<int> normalized;
        for (int value : popped) normalized.push_back(static_cast<int>(std::find(pushed.begin(),pushed.end(),value)-pushed.begin()));
        check(reused,pushed,popped,words[n].count(normalized) != 0);
    }
    std::vector<int> large(1000); std::iota(large.begin(),large.end(),0); auto reversed = large; std::reverse(reversed.begin(),reversed.end());
    check(reused,large,large,true); check(reused,large,reversed,true);
    std::vector<int> impossible{999}; impossible.insert(impossible.end(),large.begin(),large.end()-1);
    check(reused,large,impossible,false);
    std::cout << "LC946: " << checked << " complete pop permutations, 500 remapped and boundaries passed\n";
}
