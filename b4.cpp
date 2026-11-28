#include <iostream>
#include <vector>

// The original <= loop has one-past-the-end undefined behavior; g++ with
// -Wall -Wextra -pedantic did not diagnose it. The corrected LOW count is 2.
struct Product {
    const char* name;
    int price;
    int quantity;
};

int main() {
    const std::vector<Product> products{
        {"Sugar 1kg", 3000, 20},
        {"Rice 1kg", 2500, 8},
        {"Cooking oil 1L", 6500, 4},
        {"Soap bar", 1200, 30},
        {"Bread", 1800, 5},
    };

    // The original <= size() loop accesses products[size()], outside the vector;
    // that undefined behavior can read garbage or crash. Use < for valid indices.
    int low = 0;
    for (std::size_t i = 0; i < products.size(); ++i) {
        if (products[i].quantity <= 5) {
            ++low;
        }
    }
    std::cout << "LOW products: " << low << '\n';
}
