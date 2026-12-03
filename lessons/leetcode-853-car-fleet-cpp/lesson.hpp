#pragma once
#include <algorithm>
#include <utility>
#include <vector>

namespace lab {
class Solution {
public:
    int carFleet(int target, std::vector<int>& position, std::vector<int>& speed) {
        std::vector<std::pair<int, int>> cars;
        cars.reserve(position.size());
        for (std::size_t i = 0; i < position.size(); ++i)
            cars.emplace_back(position[i], speed[i]);
        std::sort(cars.begin(), cars.end(), [](const auto& a, const auto& b) {
            return a.first > b.first;
        });
        int fleets = 0;
        long long fleetDistance = 0, fleetSpeed = 1;
        for (const auto& car : cars) {
            const long long distance = target - car.first;
            // Equality means a catch exactly at the destination: still one fleet.
            if (fleets == 0 || distance * fleetSpeed > fleetDistance * car.second) {
                ++fleets;
                fleetDistance = distance;
                fleetSpeed = car.second;
            }
        }
        return fleets;
    }
};
} // namespace lab
