#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

constexpr int kBulkDiscountPercent = 10;
constexpr int kBasketDiscountPercent = 5;
constexpr long long kBasketDiscountThreshold = 50000;
constexpr long long kMaximumPrice = 1000000000;
constexpr int kMaximumQuantity = 1000000000;
constexpr std::array<long long, 8> kDenominations{{
    10000, 5000, 2000, 1000, 500, 200, 100, 50,
}};

struct Product {
    std::string name;
    long long price;
    int stock;
    long long unitsSold;
};

struct BasketLine {
    std::size_t productIndex;
    int quantity;
};

struct SaleSummary {
    long long completedSales = 0;
    long long moneyTaken = 0;
};

// Converts a line of input into one whole number and rejects trailing text.
bool parseWholeNumber(const std::string& input, long long& value) {
    std::istringstream parser(input);
    char extra = '\0';
    if (!(parser >> value) || (parser >> extra)) {
        return false;
    }
    return true;
}

// Reads a numeric value without leaving a failed stream state behind.
bool readNumber(const std::string& prompt, long long& value) {
    std::string input;
    std::cout << prompt;
    if (!std::getline(std::cin, input)) {
        return false;
    }
    if (!parseWholeNumber(input, value)) {
        std::cout << "Please enter a whole number.\n";
        return false;
    }
    return true;
}

// Lowercases text safely so product names can be compared without case.
std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                   });
    return value;
}

// Finds a product by case-insensitive name, or returns products.size().
std::size_t findProduct(const std::vector<Product>& products,
                        const std::string& name) {
    const std::string target = toLower(name);
    for (std::size_t i = 0; i < products.size(); ++i) {
        if (toLower(products[i].name) == target) {
            return i;
        }
    }
    return products.size();
}

// Returns the warning tag for the product's current stock.
std::string stockTag(int stock) {
    if (stock == 0) {
        return "OUT";
    }
    if (stock <= 5) {
        return "LOW";
    }
    return "";
}

// Prints every product, its price, stock, and any low-stock warning.
void showProducts(const std::vector<Product>& products) {
    std::cout << "\nPRODUCTS\n";
    std::cout << "Name\t\t\tPrice\tStock\tStatus\n";
    for (const Product& product : products) {
        std::cout << product.name << '\t' << product.price << '\t'
                  << product.stock << '\t' << stockTag(product.stock) << '\n';
    }
    std::cout << '\n';
}

// Adds a product after validating its unique name, price, and starting stock.
void addProduct(std::vector<Product>& products) {
    std::string name;
    while (true) {
        std::cout << "Product name: ";
        if (!std::getline(std::cin, name)) {
            return;
        }
        if (name.empty()) {
            std::cout << "Product name cannot be empty.\n";
            continue;
        }
        if (findProduct(products, name) != products.size()) {
            std::cout << "A product with that name already exists.\n";
            continue;
        }
        break;
    }

    long long price = 0;
    while (true) {
        if (!readNumber("Price (positive multiple of 50): ", price)) {
            if (!std::cin) {
                return;
            }
            continue;
        }
        if (price <= 0 || price % 50 != 0 || price > kMaximumPrice) {
            std::cout << "Price must be a positive multiple of 50 (maximum "
                      << kMaximumPrice << ").\n";
            continue;
        }
        break;
    }

    long long stock = 0;
    while (true) {
        if (!readNumber("Starting quantity: ", stock)) {
            if (!std::cin) {
                return;
            }
            continue;
        }
        if (stock < 0 || stock > kMaximumQuantity) {
            std::cout << "Quantity must be between 0 and "
                      << kMaximumQuantity << ".\n";
            continue;
        }
        break;
    }

    products.push_back({name, price, static_cast<int>(stock), 0});
    std::cout << name << " added.\n";
}

// Adds units to a named product while preventing negative or overflowing stock.
void restockProduct(std::vector<Product>& products) {
    std::string name;
    std::cout << "Product name to restock: ";
    if (!std::getline(std::cin, name)) {
        return;
    }
    const std::size_t index = findProduct(products, name);
    if (index == products.size()) {
        std::cout << "Product not found.\n";
        return;
    }

    long long amount = 0;
    if (!readNumber("Units to add: ", amount)) {
        return;
    }
    if (amount <= 0 || amount > kMaximumQuantity ||
        products[index].stock > kMaximumQuantity - amount) {
        std::cout << "Restock quantity must be positive and keep stock at or "
                     "below "
                  << kMaximumQuantity << ".\n";
        return;
    }
    products[index].stock += static_cast<int>(amount);
    std::cout << products[index].name << " now has "
              << products[index].stock << " unit(s).\n";
}

// Accepts an item only when its requested quantity fits the stock remaining.
bool canAddToBasket(const Product& product, int alreadyInBasket,
                    int requested) {
    const int available = product.stock - alreadyInBasket;
    if (requested <= 0) {
        std::cout << "Quantity must be greater than zero.\n";
        return false;
    }
    if (requested > available) {
        std::cout << "Only " << available << " unit(s) of "
                  << product.name << " are available to add.\n";
        return false;
    }
    return true;
}

// Rounds a nonnegative amount down to a multiple of 50.
long long roundDown50(long long amount) {
    return amount / 50 * 50;
}

// Calculates a rounded-down percentage without overflowing intermediate math.
long long percentageOf(long long amount, int percent) {
    return amount / 100 * percent + amount % 100 * percent / 100;
}

// Calculates a basket's line discounts, basket discount, and rounded final price.
long long calculateTotal(const std::vector<Product>& products,
                         const std::vector<BasketLine>& basket,
                         long long& bulkDiscountTotal,
                         long long& basketDiscount) {
    long long afterBulkDiscounts = 0;
    bulkDiscountTotal = 0;
    for (const BasketLine& line : basket) {
        const Product& product = products[line.productIndex];
        const long long beforeDiscount = product.price * line.quantity;
        const long long lineDiscount = line.quantity >= 10
                                           ? percentageOf(beforeDiscount,
                                                          kBulkDiscountPercent)
                                           : 0;
        bulkDiscountTotal += lineDiscount;
        afterBulkDiscounts += beforeDiscount - lineDiscount;
    }

    basketDiscount =
        afterBulkDiscounts >= kBasketDiscountThreshold
            ? percentageOf(afterBulkDiscounts, kBasketDiscountPercent)
            : 0;
    return roundDown50(afterBulkDiscounts - basketDiscount);
}

// Displays change as the fewest notes and coins from the permitted denominations.
void printChange(long long change) {
    std::cout << "Change: " << change << '\n';
    for (const long long denomination : kDenominations) {
        const long long count = change / denomination;
        change %= denomination;
        if (count > 0) {
            std::cout << "  " << denomination << " x " << count << '\n';
        }
    }
    if (change != 0) {
        std::cout << "  Unrepresentable remainder: " << change << '\n';
    }
}

// Runs one complete sale, committing stock and daily totals only after payment.
void runSale(std::vector<Product>& products, SaleSummary& summary) {
    // 1. Start a new sale with an empty basket.
    std::vector<BasketLine> basket;
    std::string name;
    while (true) {
        // 2. Ask for the next product; "done" ends basket entry.
        std::cout << "Product name (or done): ";
        if (!std::getline(std::cin, name)) {
            return; // No sale is committed if input ends.
        }
        if (toLower(name) == "done") {
            break;
        }

        // 3. Refuse unknown products.
        const std::size_t index = findProduct(products, name);
        if (index == products.size()) {
            std::cout << "Product not found.\n";
            continue;
        }

        // 4. Refuse invalid quantities and requests beyond remaining stock.
        long long requestedValue = 0;
        while (true) {
            if (!readNumber("Quantity: ", requestedValue)) {
                if (!std::cin) {
                    return;
                }
                continue;
            }
            if (requestedValue <= 0 || requestedValue > kMaximumQuantity) {
                std::cout << "Quantity must be between 1 and "
                          << kMaximumQuantity << ".\n";
                continue;
            }
            break;
        }
        int alreadyInBasket = 0;
        for (const BasketLine& line : basket) {
            if (line.productIndex == index) {
                alreadyInBasket += line.quantity;
            }
        }
        const int requested = static_cast<int>(requestedValue);
        if (!canAddToBasket(products[index], alreadyInBasket, requested)) {
            continue;
        }

        // 5. Add accepted quantities, merging repeated requests for the item.
        const auto existing = std::find_if(
            basket.begin(), basket.end(),
            [index](const BasketLine& line) {
                return line.productIndex == index;
            });
        if (existing == basket.end()) {
            basket.push_back({index, requested});
        } else {
            existing->quantity += requested;
        }
        std::cout << "Added " << requested << " x "
                  << products[index].name << ".\n";
    }

    // 6. Cancel an empty basket.
    if (basket.empty()) {
        std::cout << "Sale cancelled: basket is empty.\n";
        return;
    }

    // 7. Calculate discounts in the required order and print every receipt line.
    long long afterBulkDiscounts = 0;
    std::cout << "\nRECEIPT\n";
    for (const BasketLine& line : basket) {
        const Product& product = products[line.productIndex];
        const long long lineTotal = product.price * line.quantity;
        const long long lineDiscount =
            line.quantity >= 10
                ? percentageOf(lineTotal, kBulkDiscountPercent)
                : 0;
        const long long discountedLine = lineTotal - lineDiscount;
        afterBulkDiscounts += discountedLine;
        std::cout << product.name << " x " << line.quantity
                  << ": " << lineTotal << " before discount, "
                  << lineDiscount << " bulk discount, "
                  << discountedLine << " after discount\n";
    }
    long long bulkDiscountTotal = 0;
    long long basketDiscount = 0;
    const long long finalAmount =
        calculateTotal(products, basket, bulkDiscountTotal, basketDiscount);
    std::cout << "Subtotal after bulk discounts: " << afterBulkDiscounts << '\n'
              << "Bulk discount total: " << bulkDiscountTotal << '\n'
              << "Big basket discount: " << basketDiscount << '\n'
              << "Final amount (rounded down to 50): " << finalAmount << '\n';

    // 8. Cancel if payment input is invalid, negative, or insufficient.
    long long paid = 0;
    if (!readNumber("Amount paid: ", paid)) {
        if (std::cin) {
            std::cout << "Sale cancelled: invalid payment.\n";
        }
        return;
    }
    if (paid < 0 || paid < finalAmount) {
        std::cout << "Sale cancelled: payment is less than the final amount.\n";
        return;
    }
    if ((paid - finalAmount) % kDenominations.back() != 0) {
        std::cout << "Sale cancelled: exact change cannot be made with the "
                     "available denominations.\n";
        return;
    }

    // 9. Payment succeeded: print change and only now reduce stock.
    printChange(paid - finalAmount);
    for (const BasketLine& line : basket) {
        Product& product = products[line.productIndex];
        product.stock -= line.quantity;
        product.unitsSold += line.quantity;
    }
    ++summary.completedSales;
    summary.moneyTaken += finalAmount;
    std::cout << "Sale completed.\n";

    // 10. Finish the sale with updated stock warnings.
    for (const BasketLine& line : basket) {
        const Product& product = products[line.productIndex];
        const std::string tag = stockTag(product.stock);
        std::cout << product.name << " stock: " << product.stock;
        if (!tag.empty()) {
            std::cout << " " << tag;
        }
        std::cout << '\n';
    }
}

// Prints the day's completed sales, revenue retained, and best seller by units.
void showEndOfDayReport(const std::vector<Product>& products,
                        const SaleSummary& summary) {
    if (summary.completedSales == 0) {
        std::cout << "No completed sales today.\n";
        return;
    }

    std::cout << "Completed sales: " << summary.completedSales << '\n'
              << "Total money taken: " << summary.moneyTaken << '\n';
    long long bestUnits = 0;
    for (const Product& product : products) {
        bestUnits = std::max(bestUnits, product.unitsSold);
    }
    std::cout << "Best-selling product by units (" << bestUnits << "): ";
    bool first = true;
    for (const Product& product : products) {
        if (product.unitsSold == bestUnits) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << product.name;
            first = false;
        }
    }
    std::cout << '\n';
}

// Displays the main menu and handles valid choices until exit or end-of-input.
void runShop() {
    std::vector<Product> products{
        {"Sugar 1kg", 3000, 20, 0},
        {"Rice 1kg", 2500, 8, 0},
        {"Cooking oil 1L", 6500, 4, 0},
        {"Soap bar", 1200, 30, 0},
        {"Bread", 1800, 5, 0},
    };
    SaleSummary summary;

    while (true) {
        std::cout << "\n=== MAMA NEEMA'S SHOP ===\n"
                  << "1. Add a new product\n"
                  << "2. Show all products\n"
                  << "3. Restock a product\n"
                  << "4. New sale\n"
                  << "5. End-of-day report\n"
                  << "0. Exit\n";
        long long choice = 0;
        if (!readNumber("Choice: ", choice)) {
            if (!std::cin) {
                std::cout << "\nGoodbye.\n";
                return;
            }
            continue;
        }

        switch (choice) {
            case 1:
                addProduct(products);
                break;
            case 2:
                showProducts(products);
                break;
            case 3:
                restockProduct(products);
                break;
            case 4:
                runSale(products, summary);
                break;
            case 5:
                showEndOfDayReport(products, summary);
                break;
            case 0:
                std::cout << "Goodbye.\n";
                return;
            default:
                std::cout << "Please choose one of the listed options.\n";
                break;
        }
    }
}

int main() {
    runShop();
}
