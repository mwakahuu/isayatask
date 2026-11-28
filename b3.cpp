#include <iostream>

// Results: 55,442 -> 55,400; 48,600 -> 48,600; 49 -> 0; 50 -> 50.
// Integer division by 50 discards the leftover part of the amount.
int roundDown50(int amount) {
    return amount / 50 * 50;
}

int main() {
    const int inputs[]{55442, 48600, 49, 50};
    const int expected[]{55400, 48600, 0, 50};
    for (int i = 0; i < 4; ++i) {
        const int actual = roundDown50(inputs[i]);
        std::cout << inputs[i] << ": expected " << expected[i]
                  << ", actual " << actual << " - "
                  << (actual == expected[i] ? "PASS" : "FAIL") << '\n';
    }
}
