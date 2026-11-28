#include <iostream>
#include <string>
#include <vector>

// By value, changing the first price affects only the copy. Attempting the same
// assignment through the const reference is a compile error: the object is read-only.
struct Product {
    std::string name;
    int price;
};

void printProducts(std::vector<Product> products) {
    if (!products.empty()) {
        products.front().price = 1;
    }
    for (const Product& product : products) {
        std::cout << product.name << ": " << product.price << '\n';
    }
}

void printProducts(const std::vector<Product>& products) {
    for (const Product& product : products) {
        std::cout << product.name << ": " << product.price << '\n';
    }
    // products.front().price = 1; // Compile error: cannot assign through const.
}

int main() {
    std::vector<Product> products{{"Sugar 1kg", 3000}};
    using ByValuePrinter = void (*)(std::vector<Product>);
    using ByReferencePrinter =
        void (*)(const std::vector<Product>&);
    const ByValuePrinter printCopy =
        static_cast<ByValuePrinter>(&printProducts);
    const ByReferencePrinter printReadOnly =
        static_cast<ByReferencePrinter>(&printProducts);

    std::cout << "By-value copy:\n";
    printCopy(products);
    std::cout << "Original after by-value call: " << products.front().price << '\n';
    std::cout << "By const reference (read-only):\n";
    printReadOnly(products);
}
