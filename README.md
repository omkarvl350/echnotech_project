# Billing System – README

## Project Title

**Billing System in C**

## Project Description

The Billing System is a console-based application developed using the C programming language. This project helps shopkeepers or small businesses generate customer bills, calculate GST, store billing records, and search previous bills easily.

The system provides a simple menu-driven interface where users can:

* Create new bills
* View all saved bills
* Search bills using bill numbers
* Automatically calculate GST and grand total

This project demonstrates the practical use of:

* Structures
* Functions
* File Handling
* Loops and Conditions
* Arrays and Strings

---

## Features

* Automatic bill number generation
* Customer billing management
* Product-wise billing
* GST calculation (18%)
* File storage of bills
* Search bill functionality
* Duplicate product code validation
* Input validation for quantity and price

---

## Technologies Used

* Language: C
* Compiler: GCC / Turbo C / Code::Blocks / VS Code
* File Handling using `.txt` files

---

## File Information

* `project billing system.cpp` → Main source code
* `billno.txt` → Stores latest bill number
* `bills.txt` → Stores all generated bills

---

## Program Modules

### 1. Generate Bill Number

Automatically generates unique bill numbers using file handling.

### 2. Create Bill

Takes customer and product details, calculates totals, and saves the bill.

### 3. View Bills

Displays all previously saved bills from the file.

### 4. Search Bill

Searches and displays a bill using the bill number.

### 5. Duplicate Product Validation

Prevents entering the same product code multiple times.

---

## Concepts Used

### Structures

Used to store:

* Product details
* Bill details

### Functions

Functions are used to divide the program into smaller manageable parts.

### File Handling

Used to:

* Save bills permanently
* Read stored bills
* Maintain bill numbers

### Loops & Conditions

Used for:

* Menu operations
* Validations
* Searching records

---

## How to Run the Program

### Using GCC Compiler

```bash
gcc "project billing system.cpp" -o billing
billing
```

### Using Code::Blocks

1. Open Code::Blocks
2. Create new C project
3. Add the source file
4. Build and Run

---

## Sample Menu

```text
1. Create New Bill
2. View All Bills
3. Search Bill
4. Exit
```

---

## Advantages

* Easy to use
* Simple interface
* Reduces manual billing work
* Stores records permanently
* Fast bill searching

---

## Limitations

* Console-based interface only
* No database connectivity
* Limited product storage
* No user authentication

---

## Future Enhancements

* Add graphical user interface (GUI)
* Connect with database
* Add inventory management
* Add admin login system
* Generate PDF bills

---

## Conclusion

This Billing System project helped in understanding the practical implementation of C programming concepts like structures, functions, arrays, loops, conditions, and file handling. The project successfully achieves its objective of generating and managing customer bills efficiently.

---

## References

* C Programming by Dennis Ritchie
* Turbo C Documentation
* GCC Compiler Documentation
* GeeksforGeeks C Programming Tutorials
* W3Schools C Programming
* YouTube Tutorials on File Handling in C
