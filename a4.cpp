#include <array>
#include <iostream>

// Prices in multiples of 50, integer quantities, and the final round-down
// ensure a payable total can be returned with the available denominations.
// Change 30 cannot be represented, so report its remainder rather than hide it.
constexpr std::array<long long, 8> kDenominations{{
    10000, 5000, 2000, 1000, 500, 200, 100, 50,
}};

void calculateChange(long long amount) {
    if (amount < 0) {
        std::cout << "Change cannot be negative.\n";
        return;
    }

    long long remaining = amount;
    std::cout << "Change: " << amount << '\n';
    for (const long long denomination : kDenominations) {
        const long long count = remaining / denomination;
        remaining %= denomination;
        std::cout << denomination << ": " << count
                  << ", remaining: " << remaining << '\n';
    }
    if (remaining != 0) {
        std::cout << "Unrepresentable remainder: " << remaining << '\n';
    }
}

int main() {
    calculateChange(13650);
    std::cout << '\n';
    calculateChange(4600);
    std::cout << '\n';
    calculateChange(50);
    std::cout << '\n';
    calculateChange(30);
}
