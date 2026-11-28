#include <iostream>
#include <string>
#include <vector>

bool canAddToBasket(const std::string& productName, int stock,
                    int alreadyInBasket, int requested) {
    if (requested <= 0) {
        std::cout << "Rejected: quantity must be greater than zero.\n";
        return false;
    }
    const int available = stock - alreadyInBasket;
    if (requested > available) {
        std::cout << "Rejected: " << available << " " << productName
                  << " unit(s) are available.\n";
        return false;
    }
    std::cout << "Accepted: " << requested << " " << productName
              << " unit(s).\n";
    return true;
}

void runTest(const std::string& label, int stock, int inBasket,
             int requested, bool expected) {
    std::cout << label << " (expected "
              << (expected ? "accepted" : "rejected") << "): ";
    const bool actual = canAddToBasket("test product", stock, inBasket, requested);
    std::cout << "actual " << (actual ? "accepted" : "rejected")
              << " - " << (actual == expected ? "PASS" : "FAIL") << "\n\n";
}

int main() {
    std::cout << "Rice has 8 in stock.\n";
    int riceInBasket = 0;
    if (canAddToBasket("Rice 1kg", 8, riceInBasket, 5)) {
        riceInBasket += 5;
    }
    if (canAddToBasket("Rice 1kg", 8, riceInBasket, 4)) {
        riceInBasket += 4;
    }
    std::cout << "Rice remaining available to add: "
              << 8 - riceInBasket << "\n\n";

    runTest("Exactly all stock", 3, 1, 2, true);
    runTest("Already full basket", 3, 3, 1, false);
    runTest("Request exceeds stock", 2, 0, 3, false);
    runTest("Zero quantity", 5, 0, 0, false);
}
