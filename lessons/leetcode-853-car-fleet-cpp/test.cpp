#include "lesson.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
// For speeds 1..3, every collision/arrival occurs on a 1/6 time grid.
// Simulate moving fleets; merge before removing arrivals to include target catches.
int physical_oracle(int target, const std::vector<int>& position, const std::vector<int>& speed) {
    struct Fleet { int position; int speed; };
    std::vector<Fleet> fleets;
    for (std::size_t i = 0; i < position.size(); ++i) fleets.push_back({6*position[i],speed[i]});
    std::sort(fleets.begin(),fleets.end(),[](const Fleet& a, const Fleet& b) { return a.position < b.position; });
    int arrivals = 0;
    for (int tick = 0; !fleets.empty() && tick <= 6*target; ++tick) {
        for (auto& fleet : fleets) fleet.position += fleet.speed;
        std::vector<Fleet> front_to_back;
        for (auto it = fleets.rbegin(); it != fleets.rend(); ++it)
            if (front_to_back.empty() || it->position < front_to_back.back().position) front_to_back.push_back(*it);
        std::vector<Fleet> remaining;
        for (auto it = front_to_back.rbegin(); it != front_to_back.rend(); ++it) {
            if (it->position >= 6*target) ++arrivals; else remaining.push_back(*it);
        }
        fleets = std::move(remaining);
    }
    require(fleets.empty(), "physical oracle did not finish");
    return arrivals;
}
void check(int target, std::vector<int> position, std::vector<int> speed, int expected) {
    const auto before_position = position, before_speed = speed;
    require(lab::Solution{}.carFleet(target,position,speed) == expected, "fleet count differs from exact-tick physical simulation");
    require(position == before_position && speed == before_speed, "car inputs changed");
}
int main() {
    check(12,{9,3,0,6},{1,3,2,2},2); check(10,{4,0,8,2},{2,1,1,4},3);
    unsigned checked = 0;
    for (int target = 1; target <= 6; ++target) {
        for (unsigned mask = 1; mask < (1u<<target); ++mask) {
            std::vector<int> original;
            for (int p = 0; p < target; ++p) if (mask & (1u<<p)) original.push_back(p);
            unsigned assignments = 1; for (std::size_t i = 0; i < original.size(); ++i) assignments *= 3;
            for (unsigned code = 0; code < assignments; ++code) {
                auto digits = code; auto position = original; std::vector<int> speed(position.size());
                for (int& value : speed) { value = 1+static_cast<int>(digits%3); digits /= 3; }
                const auto shift = code%position.size();
                std::rotate(position.begin(),position.begin()+shift,position.end()); std::rotate(speed.begin(),speed.begin()+shift,speed.end());
                if (code%2) { std::reverse(position.begin(),position.end()); std::reverse(speed.begin(),speed.end()); }
                check(target,position,speed,physical_oracle(target,position,speed)); ++checked;
            }
        }
    }
    check(1000000,{0,1},{999999,999998},1); check(1000000,{0,1},{999998,999999},2);
    std::vector<int> position(100000), speed(100000,1); std::iota(position.begin(),position.end(),0);
    check(1000000,position,speed,100000);
    for (int i = 0; i < 100000; ++i) speed[i] = 1000000-position[i];
    check(1000000,position,speed,1);
    std::cout << "LC853: " << checked << " exact-tick physical scenarios and rational/size boundaries passed\n";
}
