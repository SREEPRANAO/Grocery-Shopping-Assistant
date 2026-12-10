# Grocery Shopping Assistant

A menu-driven console program written in C that maintains a grocery list, accepts the quantity and price of each item, and calculates the total bill automatically.

**Team ERRORCODE** – Department of CSE (AIML), KPR Institute of Engineering and Technology, Coimbatore
Course: C Programming – Assignment No. 2, Mini Project (Problem Statement 9)

| Name | Register Number |
|------|-----------------|
| Sreepranao B (Team Leader) | 26AM104 |
| Santhosh RK | 26AM095 |
| Tharunish S | 26AM116 |
| Siva Surya A | 26AM102 |

Submitted to: Ms. Vaishnavi S P, AP-I / AIML

## Features

- Add, view, update and remove grocery items (up to 50 items)
- Quantity must be a whole number from 1 to 1000
- Price must be greater than 0 and at most Rs. 100000
- Duplicate item names are rejected (case-insensitive)
- Amount per item (quantity × price) and grand total, to two decimal places
- Bill is displayed on screen and saved to `bill.txt`
- Robust input validation using `fgets`, `strtol` and `strtof`: letters, negative values, zero, empty names and wrong menu choices are rejected without crashing

## Menu

```
1. Add item
2. View list
3. Update item
4. Remove item
5. Calculate total bill
6. Exit
```

## How to Run

**Dev-C++ (Windows)**
1. File > New > Source File, paste the code from `grocery.c`
2. Save as `grocery.c` (the `.c` extension is required)
3. Press F11 (Compile & Run)

**Command line (GCC)**
```bash
gcc -Wall -Wextra -o grocery grocery.c
./grocery          # Linux / macOS
grocery.exe        # Windows
```

## Sample Run

Input: Rice (2 × Rs. 60), Milk (3 × Rs. 25.50), Sugar (1 × Rs. 48)

```
No.  Item                   Qty      Price       Amount
-------------------------------------------------------
1    Rice                     2      60.00       120.00
2    Milk                     3      25.50        76.50
3    Sugar                    1      48.00        48.00
-------------------------------------------------------
     TOTAL BILL                                  244.50
Bill saved to bill.txt
```

## C Concepts Used

Preprocessor directives and macros, data types, operators, structures, arrays, strings, conditional statements, loops, functions, input validation, file handling, and formatted output.

## Limitations

- The list is kept in memory only and is lost when the program exits (only the bill is saved)
- Maximum 50 items; item names up to 29 characters
- No discounts, GST, units (kg/litre), search or sorting

## Possible Enhancements

Save and load the list from a file, add GST and discounts, sort items by name or price, and build a graphical or mobile interface.

## Files

- `grocery.c` – complete source code
- `README.md` – this file
