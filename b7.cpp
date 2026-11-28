#include <iostream>
#include <string>
#include <vector>

// Removing Rice from only names shifts later names against unchanged prices and
// quantities, pairing the wrong data. A vector<Product> keeps each product's
// related fields together when an element is erased.
int main() {
    std::vector<std::string> names{
        "Sugar 1kg", "Rice 1kg", "Cooking oil 1L", "Soap bar", "Bread",
    };
    std::vector<int> prices{3000, 2500, 6500, 1200, 1800};
    std::vector<int> quantities{20, 8, 4, 30, 5};

    names.erase(names.begin() + 1);
    for (std::size_t i = 0; i < names.size(); ++i) {
        std::cout << names[i] << " | price " << prices[i]
                  << " | quantity " << quantities[i] << '\n';
    }
    std::cout << "The remaining names no longer align with the prices and quantities.\n";
}
