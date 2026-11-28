# Mama Neema's Shop (C++)

## Run the shop

Compile the menu-driven shop with a C++17 compiler:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic shop.cpp -o shop
./shop
```

The program starts with the five products from the exercise. Sales, stock, and
end-of-day totals remain in memory until the program exits.

## Exercise files

- `a1.cpp`–`a4.cpp`: basket calculation, discount ordering, stock checks, and change.
- `shop.cpp`: complete Part C system and the compiled continuation of the Part A6 plan.
- `b1.cpp`–`b8.cpp`: standalone C++ concept exercises.
- `test_plan.txt`: Part A5 cases and Part C test results.
- `note.txt`: comparison of the A1 basket and the shop receipt.

Compile any exercise independently, for example:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic a1.cpp -o a1
./a1
```