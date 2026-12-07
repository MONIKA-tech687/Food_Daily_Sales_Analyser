# 🍔 Food Truck Daily Sales Analyzer
### A C++ Console-Based Sales Recording and Analysis System

## 1. Project Overview

The **Food Truck Daily Sales Analyzer** is a C++ application designed to help a food truck maintain and review its sales records. It allows the user to enter food-item sales, store each sale permanently in a text file, view previously saved records, and generate a basic sales analysis report.

The project demonstrates core C++ programming and Object-Oriented Programming concepts, along with file handling, function templates, structures, arrays, and dynamic memory allocation.

## 2. Objective

The main objective of this project is to develop a simple and organized system that can:

- Record the name of a food item, quantity sold, and price per item.
- Automatically calculate the total amount for each sale.
- Store sales records in a text file so that records remain available after the program closes.
- Display all saved sales in a formatted tabular form.
- Calculate total revenue and the number of valid sale records.
- Identify the highest-value and lowest-value individual sale entries.
- Calculate the average sale amount using reusable function templates.

## 3. Problem Statement

Maintaining food truck sales manually can make it difficult to keep records organized and review sales performance. This project provides a small console-based solution to record sales, preserve them in a file, and calculate useful summary statistics from the saved records.

## 4. Main Features

1. **Record a New Sale** – Accepts the food item name, quantity, and unit price.
2. **Automatic Calculation** – Calculates `quantity × unit price`.
3. **Input Validation** – Rejects zero or negative quantity and price values.
4. **Persistent Storage** – Appends each successful sale to `sales.txt`.
5. **View Saved Sales** – Reads and displays the saved records.
6. **Sales Summary** – Displays the number of records and total revenue.
7. **Sales Analysis** – Calculates the highest, lowest, and average individual sale amounts.
8. **Menu-Driven Interface** – Lets the user select an operation from a repeated menu.

## 5. Header Files Used

| Header file | Purpose in this project |
|---|---|
| `<iostream>` | Provides `cin` and `cout` for console input and output. |
| `<iomanip>` | Provides formatting manipulators such as `setw()`, `fixed`, `setprecision()`, `left`, and `right`. |
| `<fstream>` | Provides file stream classes `ifstream` and `ofstream` for reading and writing files. |
| `<string>` | Provides the `string` data type and string operations used for item names and file data. |

`using namespace std;` allows standard-library names such as `cout`, `string`, and `ifstream` to be used without writing the `std::` prefix.

## 6. Program Structure and Functionalities

### A. `struct Sale`

Stores the details related to one sale:

- `itemName` – name of the food item.
- `quantity` – number of units sold.
- `unitPrice` – price of one unit.
- `totalAmount` – calculated sale amount.

### B. `class Item`

Represents one item sale. It contains a private `Sale` data member and the following public member functions:

| Function | Functionality |
|---|---|
| `inputSale()` | Takes the item name, quantity, and unit price from the user; validates positive quantity and price; calculates the total amount. |
| `getSale() const` | Returns the stored `Sale` structure without modifying the object. |
| `display() const` | Displays the sale details in aligned columns. This member function is available for formatted display; the saved-record listing currently formats the fields directly. |

### C. Function Templates

The project uses function templates so that the same comparison or calculation logic can work with different numeric data types.

| Template function | Functionality |
|---|---|
| `findBest(T values[], int size)` | Returns the largest value in the supplied array. |
| `findWorst(T values[], int size)` | Returns the smallest value in the supplied array. |
| `findAverage(T values[], int size)` | Calculates and returns the arithmetic mean of the supplied values as a `double`. |

In this project, these functions analyse individual sale amounts read from the file. Therefore, “best” and “worst” refer to the highest and lowest **individual sale amounts**, not the most-sold and least-sold food items by quantity.

### D. `class TruckAnalyzer`

This is the main management class. It controls sale recording, file operations, and report generation.

**Data members:**

| Data member | Purpose |
|---|---|
| `Item* items` | Pointer to a dynamically allocated array of `Item` objects for the current program session. |
| `capacity` | Maximum number of sales that can be entered during the current session. |
| `count` | Number of sales successfully recorded during the current session. |
| `fileName` | Name of the file used for persistent storage (`sales.txt`). |

**Constructor: `TruckAnalyzer(int size, string file)`**

Initializes the capacity, sets the current-session count to zero, stores the file name, and dynamically allocates an array of `Item` objects using `new`.

**Destructor: `~TruckAnalyzer()`**

Releases the dynamically allocated `items` array using `delete[]` when the object is destroyed.

**Member functions:**

| Function | Functionality |
|---|---|
| `recordSales()` | Checks the session capacity, accepts a sale through `inputSale()`, obtains the sale data, and appends it to the file. It increments the session count after a successful write. |
| `showSavedSales()` | Opens the sales file for reading, reads saved fields, converts numeric text using `stoi()` and `stod()`, displays valid records, and calculates record count and total revenue. |
| `generateReport()` | Reads sale records from the file, stores names and sale amounts in dynamic arrays, calls the template functions, displays the highest, lowest, and average sale amounts, and releases the temporary arrays. |

### E. `main()`

The entry point of the program. It:

1. Displays the project title.
2. Takes and validates the session capacity.
3. Creates a `TruckAnalyzer` object.
4. Displays the menu repeatedly using a `do-while` loop.
5. Uses a `switch` statement to call the selected operation.
6. Ends when the user selects option 4.

## 7. File Handling

The project uses a text file named **`sales.txt`**.

| File stream / mode | Use |
|---|---|
| `ofstream` | Opens a file for writing. |
| `ifstream` | Opens a file for reading. |
| `ios::app` | Opens the file in append mode so new records are added at the end instead of replacing earlier records. |
| `close()` | Closes an opened file stream. |

Each saved record uses the pipe character (`|`) as a field separator. A record has this general format:

```text
FoodItemName|Quantity|UnitPrice|TotalAmount
```

Example:

```text
Burger|5|100.00|500.00
Pizza|3|150.00|450.00
```

The program reads the text fields and converts numeric values using:
- `stoi()` – converts a string to an integer.
- `stod()` – converts a string to a double.

A `try-catch` block handles invalid numeric conversions while reading records.

## 8. Concepts Demonstrated

| Concept | Where it is used |
|---|---|
| Structure | `Sale` groups related sale data. |
| Classes and objects | `Item` and `TruckAnalyzer`; `truck` is an object of `TruckAnalyzer`. |
| Encapsulation | `Item` keeps its `sale` data member private and exposes public member functions. |
| Constructor | Initializes a `TruckAnalyzer` object. |
| Destructor | Releases the dynamically allocated `items` array. |
| Function templates | Generic functions for maximum, minimum, and average calculations. |
| Dynamic memory allocation | `new Item[capacity]`, `new double[maxRecords]`, and `new string[maxRecords]`. |
| File handling | Reads from and writes to `sales.txt`. |
| Exception handling | `try-catch` handles conversion errors while reading saved data. |
| Arrays and loops | Store and process records and calculate statistics. |
| Menu-driven programming | `do-while` loop and `switch` statement manage user choices. |

**Scope note:** This implementation does not use inheritance or runtime polymorphism.

## 9. Program Workflow

```text
START
  |
  v
Enter session capacity
  |
  v
Display main menu
  |
  +---- 1. Record sale
  |        |
  |        v
  |   Enter item details
  |        |
  |        v
  |   Calculate total amount
  |        |
  |        v
  |   Append record to sales.txt
  |
  +---- 2. Display saved sales
  |        |
  |        v
  |   Read sales.txt and display records
  |        |
  |        v
  |   Show record count and total revenue
  |
  +---- 3. Generate report
  |        |
  |        v
  |   Read sale amounts from file
  |        |
  |        v
  |   Find highest, lowest and average amounts
  |
  +---- 4. Exit
           |
           v
          END
```

## 10. How to Compile and Run

### Requirements
- A C++ compiler such as GCC (MinGW-w64 / MSYS2).
- Visual Studio Code or another C++ editor.
- The source file `main.cpp`.

### Using the VS Code terminal (PowerShell)

Open the terminal in the folder containing `main.cpp`, then run:

```powershell
g++ main.cpp -o foodtruck.exe
```

If compilation succeeds, run:

```powershell
.\foodtruck.exe
```

## 11. Menu Options

| Option | Operation |
|---|---|
| `1` | Record a new sale |
| `2` | Display all saved sales |
| `3` | Generate the sales analysis report |
| `4` | Exit the application |

## 12. Sample Calculation

Suppose the user enters:

- Food item: Burger
- Quantity: 5
- Unit price: ₹100

The program calculates:

```text
Total Amount = Quantity × Unit Price
             = 5 × 100
             = Rs. 500.00
```

The record is then appended to `sales.txt`.

## 13. Current Implementation Notes

- The session `capacity` limits the number of sales that can be recorded in one program run. Previously saved records remain in the file.
- The report reads at most **1,000 valid sale records** because its temporary arrays have a maximum size of 1,000.
- The analysis compares individual sale amounts. It does not combine multiple records with the same food-item name or rank items by total quantity sold.
- Keep `sales.txt` in the program's working directory so the application reads and writes the expected file.
- The `sales.txt` file is created when the first sale is successfully recorded.

## 14. Future Enhancements

Possible future improvements include:
- Search sales by food-item name.
- Calculate total quantity sold for each food item.
- Add date-wise or day-wise sales summaries.
- Export reports in CSV format.
- Add edit and delete options for saved records.

## 15. Conclusion

The Food Truck Daily Sales Analyzer provides a simple way to record, store, display, and analyse food truck sales. It brings together important C++ concepts such as structures, classes, encapsulation, constructors, destructors, function templates, dynamic memory allocation, exception handling, and file handling in one practical console-based project.

---

**Developed as an academic C++ / OOPS project — P170: Food Truck Daily Sales Analyzer.**
