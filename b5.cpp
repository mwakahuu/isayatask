#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

// Case-insensitive comparison matches "Sugar 1kg" with "sugar 1KG", but not
// "Sugar 2kg"; lowercasing both names makes the comparison consistent.
std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                   });
    return value;
}

bool sameName(const std::string& first, const std::string& second) {
    return toLower(first) == toLower(second);
}

int main() {
    const bool sameCaseInsensitive = sameName("Sugar 1kg", "sugar 1KG");
    const bool differentProduct = sameName("Sugar 1kg", "Sugar 2kg");
    std::cout << "\"Sugar 1kg\" and \"sugar 1KG\": "
              << (sameCaseInsensitive ? "match" : "do not match") << '\n'
              << "\"Sugar 1kg\" and \"Sugar 2kg\": "
              << (differentProduct ? "match" : "do not match") << '\n';
}
