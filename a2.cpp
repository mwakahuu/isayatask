#include <iostream>
#include <string>
#include <vector>

struct Product {
    std::string name;
    long long price;
    int quantity;
};

struct BasketLine {
    int productIndex;
    int quantity;
};

long long correctTotal(const std::vector<Product>& products,
                       const std::vector<BasketLine>& basket) {
    long long afterBulkDiscounts = 0;
    for (const BasketLine& line : basket) {
        const long long lineTotal =
            products[line.productIndex].price * line.quantity;
        afterBulkDiscounts += lineTotal -
                              (line.quantity >= 10 ? lineTotal / 10 : 0);
    }
    const long long afterBasketDiscount =
        afterBulkDiscounts >= 50000
            ? afterBulkDiscounts - afterBulkDiscounts * 5 / 100
            : afterBulkDiscounts;
    return afterBasketDiscount / 50 * 50;
}

long long carelessTotal(const std::vector<Product>& products,
                        const std::vector<BasketLine>& basket) {
    long long beforeBulkDiscounts = 0;
    long long afterBulkDiscounts = 0;
    for (const BasketLine& line : basket) {
        const long long lineTotal =
            products[line.productIndex].price * line.quantity;
        beforeBulkDiscounts += lineTotal;
        afterBulkDiscounts += lineTotal -
                              (line.quantity >= 10 ? lineTotal / 10 : 0);
    }

    // Checking the threshold before bulk discounts wrongly grants the basket discount.
    const long long afterBasketDiscount =
        beforeBulkDiscounts >= 50000
            ? afterBulkDiscounts - afterBulkDiscounts * 5 / 100
            : afterBulkDiscounts;
    return afterBasketDiscount / 50 * 50;
}

int main() {
    const std::vector<Product> products{
        {"Sugar 1kg", 3000, 20},
        {"Soap bar", 1200, 30},
    };
    const std::vector<BasketLine> basket{{0, 10}, {1, 20}};
    const long long correct = correctTotal(products, basket);
    const long long careless = carelessTotal(products, basket);

    std::cout << "Correct total: " << correct << '\n'
              << "Careless total: " << careless << '\n'
              << "Money lost with careless calculation: "
              << correct - careless << '\n';
}
