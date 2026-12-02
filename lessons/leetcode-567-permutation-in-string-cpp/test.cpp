#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
bool oracle(std::string pattern, const std::string& text) {
    if (pattern.size() > text.size()) return false;
    std::sort(pattern.begin(),pattern.end());
    for (std::size_t begin = 0; begin+pattern.size() <= text.size(); ++begin) {
        auto candidate = text.substr(begin,pattern.size()); std::sort(candidate.begin(),candidate.end());
        if (candidate == pattern) return true;
    }
    return false;
}
std::vector<std::string> strings(int max_length) {
    std::vector<std::string> result; unsigned count = 3;
    for (int length = 1; length <= max_length; ++length) {
        for (unsigned code = 0; code < count; ++code) {
            auto digits = code; std::string text;
            for (int i = 0; i < length; ++i) { text += static_cast<char>('a'+digits%3); digits /= 3; }
            result.push_back(text);
        }
        count *= 3;
    }
    return result;
}
void check(const std::string& pattern, const std::string& text, bool expected) {
    require(lab::Solution{}.checkInclusion(pattern,text) == expected,
            "permutation window differs from sorted-substring oracle");
}
int main() {
    check("cab","xxacbyy",true); check("cab","xxaccbyy",false);
    check("aab","abb",false); check("aab","xxaba",true); check("abcd","abc",false);
    const auto patterns = strings(4), texts = strings(6); unsigned checked = 0;
    for (const auto& pattern : patterns) for (const auto& text : texts) {
        check(pattern,text,oracle(pattern,text)); ++checked;
    }
    std::mt19937 random(567);
    for (int trial = 0; trial < 500; ++trial) {
        std::string pattern, text;
        for (unsigned i = 0, length = 1+random()%20; i < length; ++i) pattern += static_cast<char>('a'+random()%26);
        for (unsigned i = 0, length = 1+random()%40; i < length; ++i) text += static_cast<char>('a'+random()%26);
        if (trial%2 == 0) {
            auto permuted = pattern; std::shuffle(permuted.begin(),permuted.end(),random); text += permuted;
        }
        check(pattern,text,oracle(pattern,text));
    }
    check(std::string(10000,'a'),std::string(10000,'a'),true);
    check(std::string(10000,'a'),std::string(9999,'a')+'b',false);
    check("z",std::string(9999,'a')+'z',true);
    check(std::string(9999,'a')+'b',std::string(10000,'a'),false);
    std::cout << "LC567: " << checked << " exhaustive pattern/text pairs, 500 random and boundaries passed\n";
}
