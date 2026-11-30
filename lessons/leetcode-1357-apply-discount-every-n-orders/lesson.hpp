#pragma once
#include <array>
#include <cstddef>
#include <vector>

namespace lab {
class Cashier {
    std::array<int,201> price_{};
    int period_;
    int discount_;
    int customers_ = 0;
public:
    Cashier(int n, int discount, std::vector<int>& products, std::vector<int>& prices)
        : period_(n), discount_(discount) {
        for (std::size_t i = 0; i < products.size(); ++i) price_[products[i]] = prices[i];
    }

    double getBill(std::vector<int> product, std::vector<int> amount) {
        long long subtotal = 0;
        for (std::size_t i = 0; i < product.size(); ++i)
            subtotal += 1LL * price_[product[i]] * amount[i];
        if (++customers_ == period_) {
            customers_ = 0;
            return subtotal * (100 - discount_) / 100.0;
        }
        return static_cast<double>(subtotal);
    }
};
}  // namespace lab
