#include <iostream>
#include <string>

// Before the fix, this prints 5: addStock receives a copy, so sugar is unchanged.
// Changing the parameter to Product& updates the original object; fixed output: 15.
struct Product {
    std::string name;
    int price;
    int quantity;
};

void addStock(Product& product, int amount) {
    product.quantity += amount;
}

int main() {
    Product sugar{"Sugar 1kg", 3000, 5};
    addStock(sugar, 10);
    std::cout << sugar.quantity << '\n';
}
