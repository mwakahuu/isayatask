#include <iostream>

// The original expressions print 144 and 140: dividing by 100 first truncates
// 14.4 to 14. The function computes 10% and rounds down for whole-number money.
int tenPercent(int amount) {
    return amount / 10;
}

int main() {
    const int total = 1440;
    std::cout << total * 10 / 100 << '\n';
    std::cout << total / 100 * 10 << '\n';
    std::cout << "tenPercent(1440): " << tenPercent(1440) << '\n';
    std::cout << "tenPercent(14400): " << tenPercent(14400) << '\n';
}
