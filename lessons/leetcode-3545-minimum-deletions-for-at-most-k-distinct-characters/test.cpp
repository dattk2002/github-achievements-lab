#include "lesson.hpp"

#include <bitset>
#include <iostream>
#include <string>

namespace lab {

int bruteForce(const std::string& s, int k) {
    const int n = static_cast<int>(s.size());
    int best = n;
    for (unsigned mask = 0; mask < (1u << n); ++mask) {
        std::bitset<26> letters;
        int deleted = n;
        for (int i = 0; i < n; ++i) {
            if (mask & (1u << i)) {
                letters.set(s[i] - 'a');
                --deleted;
            }
        }
        if (static_cast<int>(letters.count()) <= k && deleted < best) {
            best = deleted;
        }
    }
    return best;
}

bool check(const std::string& s, int k, int expected) {
    const int actual = Solution{}.minDeletion(s, k);
    if (actual == expected) return true;
    std::cerr << "s=" << s << ", k=" << k << ", expected " << expected
              << ", got " << actual << '\n';
    return false;
}

bool checkShortStrings(const std::string& s) {
    if (!s.empty()) {
        for (int k = 1; k <= 4; ++k) {
            if (!check(s, k, bruteForce(s, k))) return false;
        }
    }
    if (s.size() == 6) return true;
    for (char c : std::string("amz")) {
        if (!checkShortStrings(s + c)) return false;
    }
    return true;
}

}  // namespace lab

int main() {
    using lab::check;
    if (!check("z", 1, 0) ||
        !check("banana", 2, 1) ||
        !check("banana", 1, 3) ||
        !check("coco", 2, 0) ||
        !check("pepper", 16, 0) ||
        !check("wxyzwxyz", 2, 4) ||
        !check("zzzzzzzzzzzzzzzz", 1, 0) ||
        !check("abcdefghijklmnop", 1, 15) ||
        !check("abcdefghijklmnop", 16, 0) ||
        !lab::checkShortStrings("")) return 1;
    return 0;
}
