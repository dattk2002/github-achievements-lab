#include "lesson.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(EXIT_FAILURE); }
}
void near(double actual, long double expected) {
    require(std::isfinite(actual) && std::fabs(static_cast<long double>(actual) - expected) <= 1e-5L,
            "bill differs from literal or independent rational oracle");
}
// Look up each ID by scanning the catalog; count total customer calls externally.
long double oracle(const std::vector<int>& ids, const std::vector<int>& prices,
                   const std::vector<int>& product, const std::vector<int>& amount,
                   int call, int n, int discount) {
    long long subtotal = 0;
    for (std::size_t j = 0; j < product.size(); ++j) {
        bool found = false;
        for (std::size_t i = 0; i < ids.size(); ++i) {
            if (ids[i] == product[j]) { subtotal += 1LL * prices[i] * amount[j]; found = true; break; }
        }
        require(found, "invalid test product");
    }
    const long long numerator = subtotal * (call % n == 0 ? 100 - discount : 100);
    return static_cast<long double>(numerator) / 100;
}
int main() {
    std::vector<int> ids{8,2,19}, prices{125,40,215};
    const auto original_ids = ids, original_prices = prices;
    lab::Cashier cashier(2, 15, ids, prices);
    require(ids == original_ids && prices == original_prices, "constructor mutated catalog");
    near(cashier.getBill({19,2},{2,3}), 550);
    near(cashier.getBill({8},{3}), 318.75L);
    near(cashier.getBill({8},{1}), 125);
    near(cashier.getBill({19},{1}), 182.75L);
    ids[0] = 200; prices[0] = 1;
    near(cashier.getBill({8},{2}), 250); // Own the original catalog, no borrowed arrays.
    std::vector<int> one{200}, price{999};
    lab::Cashier fractional(1,33,one,price);
    near(fractional.getBill({200},{999}), 668660.67L);
    unsigned checked = 0;
    for (int n = 1; n <= 9; ++n) {
        for (int discount = 0; discount <= 100; ++discount) {
            std::vector<int> catalog{200,7,61,2}, costs{999,13,301,1000};
            lab::Cashier subject(n,discount,catalog,costs);
            for (int call = 1; call <= 33; ++call) {
                std::vector<int> product, amount;
                for (int i = 0; i < 1 + call % 4; ++i) {
                    product.push_back(catalog[(call+i)%4]); amount.push_back(1 + (call+3*i)%1000);
                }
                const auto before_product = product, before_amount = amount;
                near(subject.getBill(product,amount), oracle(catalog,costs,product,amount,call,n,discount));
                require(product == before_product && amount == before_amount, "bill inputs mutated");
                ++checked;
            }
        }
    }
    std::vector<int> all(200), max_prices(200,1000), max_amount(200,1000);
    std::iota(all.begin(),all.end(),1);
    lab::Cashier large(2,1,all,max_prices);
    near(large.getBill(all,max_amount),200000000);
    near(large.getBill(all,max_amount),198000000); // Scaling intermediate exceeds int32.
    lab::Cashier free(1,100,all,max_prices); near(free.getBill(all,max_amount),0);
    lab::Cashier long_period(10000,100,all,max_prices);
    for (int i = 0; i < 1000; ++i) near(long_period.getBill({200},{1000}),1000000);
    std::vector<int> small{2}, small_price{55};
    lab::Cashier a(2,20,small,small_price), b(3,50,small,small_price);
    near(a.getBill({2},{1}),55); near(b.getBill({2},{1}),55);
    near(a.getBill({2},{1}),44); near(b.getBill({2},{1}),55); near(b.getBill({2},{1}),27.5L);
    std::cout << "LC1357: " << checked << " oracle bills plus fractional/state/boundary cases passed\n";
}
