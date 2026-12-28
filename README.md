# SWYNEX | Inventory Billing CLI

A menu-driven **Inventory Billing and Validation System** written in C. This project demonstrates structured record handling, strict numeric input validation, invoice calculations, stock checks, and CSV-based data persistence.

> **Internship:** SWYNEX Technologies — App Development Internship  
> **Task:** Implement Menu and Validation  
> **Language:** C

---

## Overview

The application loads inventory records from a CSV file and provides an interactive command-line menu to view inventory details, calculate invoice totals, update item quantities, and save the updated records.

It is designed as a practical exercise in modular C programming, structures, arrays, string handling, input validation, and file operations.

## Features

- **CSV input:** Loads inventory records from `practice-data.csv` or a filename supplied as a command-line argument.
- **Interactive menu:** Offers options to view inventory, update quantities, save records, and exit.
- **Inventory overview:** Displays item IDs, names, quantities, unit prices, stock levels, line totals, and stock status.
- **Invoice calculations:** Calculates line totals and grand totals using integer cents to avoid floating-point currency arithmetic.
- **Strict quantity validation:** Rejects empty, non-numeric, decimal, zero, negative, and malformed quantity inputs.
- **Stock monitoring:** Flags records where the requested quantity is greater than the available stock.
- **CSV persistence:** Saves the current inventory records to `inventory_saved.csv`.

## Application Workflow

```text
       Start application
              |
              v
      Load inventory CSV
              |
              v
        Display menu
              |
      +-------+-------+-------+
      |       |       |       |
      v       v       v       v
    View   Update   Save    Exit
   records quantity  CSV
      |       |
      |   Validate input
      |       |
      |   Update quantity
      |       |
      +-------+-------> Back to menu
```

## Menu Options

| Option | Action | Description |
| --- | --- | --- |
| 1 | View Inventory & Invoice Totals | Displays all loaded records, stock status, line totals, and grand totals |
| 2 | Update Item Quantity | Finds an item by ID and accepts a strictly validated positive whole number |
| 3 | Save Inventory | Writes the current records to `inventory_saved.csv` |
| 4 | Exit | Closes the application |

## Validation and Stock Behaviour

The quantity input must be a positive whole number. The application rejects:

- Empty input
- Alphabetic or mixed alphanumeric input
- Decimal values
- Zero and negative values
- Values outside the supported integer range

If a valid requested quantity exceeds the available stock, the application displays a warning and still updates the quantity. The record is then marked `INSUFFICIENT_STOCK` when inventory is displayed. This behaviour is intentional in the current implementation: it warns rather than blocking the update.

## Tech Stack and C Concepts

| Area | Used in this project |
| --- | --- |
| Language | C |
| Compiler | GCC |
| Data modelling | Structures (`typedef struct`) |
| Storage | Fixed-size arrays |
| Input handling | `fgets()`, `strtol()`, string validation |
| File handling | `fopen()`, `fgets()`, `fprintf()`, `fclose()` |
| String operations | `strtok()`, `strcmp()`, `strncpy()` |
| Calculations | Integer-cent arithmetic and `long long` totals |

## Repository Structure

| File | Purpose |
| --- | --- |
| `menu_app.c` | Main C source code containing menu logic, validation, calculations, and CSV operations |
| `practice-data.csv` | Synthetic input dataset containing 24 sample inventory records |
| `inventory_saved.csv` | Example CSV output containing saved inventory records |
| `sample-output.txt` | Sample terminal session demonstrating application behaviour |
| `menu_app.exe` | Precompiled Windows executable |

## Getting Started

### Requirements

- GCC compiler (MinGW-w64 on Windows or GCC on Linux)
- Command Prompt, PowerShell, or a terminal

### 1. Clone the repository

```bash
git clone https://github.com/subhrax01/SWYNEX-Implement-menu-and-validation.git
cd SWYNEX-Implement-menu-and-validation
```

### 2. Compile the source code

**Windows:**
```bash
gcc menu_app.c -o menu_app.exe
```

**Linux / macOS:**
```bash
gcc menu_app.c -o menu_app
```

### 3. Run the application

**Windows:**
```bash
menu_app.exe practice-data.csv
```

**Linux / macOS:**
```bash
./menu_app practice-data.csv
```

The program also uses `practice-data.csv` by default if no input filename is supplied.

## Sample Data Format

The CSV file uses the following column order:

```csv
item_id,name,quantity,unit_price,stock
```

The sample dataset contains 24 synthetic records. Unit prices are stored as integer cents; for example, `105` represents $1.05.

## Sample Output

A sample terminal session is available in [`sample-output.txt`](sample-output.txt). It demonstrates loading the sample records, displaying inventory totals, updating a quantity, saving the records, and exiting.

## Scope and Limitations

- This is an educational command-line prototype, not a production billing or inventory platform.
- The application supports up to 100 inventory records.
- The CSV parser expects simple comma-separated fields and does not implement quoted-field CSV escaping.
- Data is saved only when the user selects the Save option.
- The current implementation warns about insufficient stock but does not prevent the quantity update.
- There is no database, graphical interface, authentication, or multi-user support.

## Author

**Subhranil Paul**  
B.Sc. Computer Science (Honours) Student  
SWYNEX Technologies — App Development Internship

---

*Built to practise C programming, menu-driven applications, input validation, inventory calculations, and file handling.*
