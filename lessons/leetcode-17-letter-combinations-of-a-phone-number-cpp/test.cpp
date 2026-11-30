#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// Encode every Cartesian choice as a mixed-radix integer, without recursion.
std::set<std::string> oracle(const std::string& digits) {
    if (digits.empty()) return {};
    const std::vector<std::string> keypad{"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    std::size_t count = 1;
    for (char digit : digits) count *= keypad[digit-'2'].size();
    std::set<std::string> result;
    for (std::size_t code = 0; code < count; ++code) {
        auto remaining = code; std::string combination;
        for (char digit : digits) {
            const auto& letters = keypad[digit-'2'];
            combination += letters[remaining%letters.size()]; remaining /= letters.size();
        }
        result.insert(combination);
    }
    return result;
}
void check(lab::Solution& solution, const std::string& digits) {
    const auto output = solution.letterCombinations(digits);
    const std::set<std::string> actual(output.begin(),output.end());
    require(actual == oracle(digits), "keypad combinations incomplete or invalid");
    require(actual.size() == output.size(), "duplicate keypad combination");
}
int main() {
    lab::Solution reused;
    const auto output = reused.letterCombinations("79");
    const std::set<std::string> expected{"pw","px","py","pz","qw","qx","qy","qz", "rw","rx","ry","rz","sw","sx","sy","sz"};
    require(std::set<std::string>(output.begin(),output.end()) == expected, "digits 7/9 must each have four letters");
    unsigned checked = 0, configurations = 8;
    for (int n = 1; n <= 4; ++n) {
        for (unsigned code = 0; code < configurations; ++code) {
            auto remaining = code; std::string digits;
            for (int i = 0; i < n; ++i) { digits += static_cast<char>('2'+remaining%8); remaining /= 8; }
            check(reused,digits); ++checked;
        }
        configurations *= 8;
    }
    check(reused,""); check(reused,"2"); check(reused,"9999"); check(reused,"2222");
    require(reused.letterCombinations("9999").size() == 256, "maximum output count");
    std::cout << "LC17: " << checked << " exhaustive digit strings and repeated-call boundaries passed\n";
}
