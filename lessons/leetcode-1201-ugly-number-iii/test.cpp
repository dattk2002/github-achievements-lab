#include "lesson.hpp"
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
void check(int n, int a, int b, int c, int expected) {
    require(lab::Solution{}.nthUglyNumber(n,a,b,c) == expected,
            "ranked union of multiples differs from independent enumeration");
}
int main() {
    check(8,4,6,9,20); // 4,6,8,9,12,16,18,20.
    unsigned checked = 0;
    for (int a = 1; a <= 10; ++a)
        for (int b = 1; b <= 10; ++b)
            for (int c = 1; c <= 10; ++c) {
                std::vector<int> sequence;
                for (int value = 1; sequence.size() < 60; ++value)
                    if (value%a == 0 || value%b == 0 || value%c == 0) sequence.push_back(value);
                for (int n = 1; n <= 60; ++n) { check(n,a,b,c,sequence[n-1]); ++checked; }
            }
    check(1000000000,1,1,1,1000000000); // Raw inclusion-exclusion sum can be 6e9.
    check(1000000000,2,2,2,2000000000);
    check(2000,1000000,1000000,1000000,2000000000); // abc=1e18.
    check(1000000000,1000000000,1000000000,1,1000000000);
    check(500,6,12,18,3000);
    const int a = 999983, b = 999979, c = 999961;
    check(1,a,b,c,999961); check(3,a,b,c,999983); check(4,a,b,c,1999922);
    // Union of the first 1000 multiples of each divisor, sorted independently.
    std::set<long long> multiples;
    for (int k = 1; k <= 1000; ++k) {
        multiples.insert(1LL*k*a); multiples.insert(1LL*k*b); multiples.insert(1LL*k*c);
    }
    auto nth = multiples.begin(); std::advance(nth,999);
    check(1000,a,b,c,static_cast<int>(*nth));
    std::cout << "LC1201: " << checked << " exhaustive ranks and 64-bit boundary cases passed\n";
}
