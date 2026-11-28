#include <array>
#include <iostream>
#include <string>

struct Product {
    std::string name;
    long long price;
    int stock;
};

struct BasketLine {
    int productIndex;
    int quantity;
};

constexpr int kBulkDiscountPercent = 10;
constexpr int kBasketDiscountPercent = 5;
constexpr long long kBasketDiscountThreshold = 50000;

long long roundDown50(long long amount) {
    return amount / 50 * 50;
}

int main() {
    std::array<Product, 5> products{{
        {"Sugar 1kg", 3000, 20},
        {"Rice 1kg", 2500, 8},
        {"Cooking oil 1L", 6500, 4},
        {"Soap bar", 1200, 30},
        {"Bread", 1800, 5},
    }};
    const std::array<BasketLine, 4> basket{{
        {0, 10}, {3, 12}, {2, 2}, {4, 3},
    }};

    long long afterBulkDiscounts = 0;
    std::cout << "A1 receipt\n";
    for (const BasketLine& line : basket) {
        const Product& product = products[line.productIndex];
        const long long beforeDiscount = product.price * line.quantity;
        const long long bulkDiscount =
            line.quantity >= 10 ? beforeDiscount * kBulkDiscountPercent / 100 : 0;
        const long long afterDiscount = beforeDiscount - bulkDiscount;
        afterBulkDiscounts += afterDiscount;

        std::cout << product.name << " x " << line.quantity
                  << ": " << beforeDiscount << " before bulk discount, "
                  << bulkDiscount << " discount, " << afterDiscount
                  << " after discount\n";
    }

    const long long basketDiscount =
        afterBulkDiscounts >= kBasketDiscountThreshold
            ? afterBulkDiscounts * kBasketDiscountPercent / 100
            : 0;
    const long long beforeRounding = afterBulkDiscounts - basketDiscount;
    const long long finalAmount = roundDown50(beforeRounding);
    std::cout << "Basket after bulk discounts: " << afterBulkDiscounts << '\n'
              << "Big basket discount: " << basketDiscount << '\n'
              << "Before rounding: " << beforeRounding << '\n'
              << "Final amount: " << finalAmount << '\n';

    constexpr long long paid = 60000;
    long long change = paid - finalAmount;
    constexpr std::array<long long, 8> denominations{{
        10000, 5000, 2000, 1000, 500, 200, 100, 50,
    }};
    std::cout << "Paid: " << paid << "\nChange: " << change << '\n';
    for (const long long denomination : denominations) {
        const long long count = change / denomination;
        change %= denomination;
        if (count > 0) {
            std::cout << denomination << " x " << count << '\n';
        }
    }

    std::cout << "New stock:\n";
    for (Product& product : products) {
        for (const BasketLine& line : basket) {
            if (products[line.productIndex].name == product.name) {
                product.stock -= line.quantity;
            }
        }
        std::cout << product.name << ": " << product.stock;
        if (product.stock == 0) {
            std::cout << " OUT";
        } else if (product.stock <= 5) {
            std::cout << " LOW";
        }
        std::cout << '\n';
    }
}
