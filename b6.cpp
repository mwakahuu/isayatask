#include <iostream>
#include <sstream>
#include <string>

// With only `std::cin >> choice`, entering abc sets failbit and later reads
// fail too unless the stream is cleared and the bad line is discarded.
// This version reports the error and safely asks again.
int main() {
    std::string input;
    while (true) {
        std::cout << "Enter a menu number (9 to exit): ";
        if (!std::getline(std::cin, input)) {
            std::cout << "\nInput ended; exiting safely.\n";
            return 0;
        }

        std::istringstream parser(input);
        int choice = 0;
        char extra = '\0';
        if (!(parser >> choice) || (parser >> extra)) {
            std::cout << "Please enter a number\n";
            continue;
        }
        if (choice == 9) {
            break;
        }
        std::cout << "You chose " << choice << '\n';
    }
    std::cout << "Goodbye\n";
}
