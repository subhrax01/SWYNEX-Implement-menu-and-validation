# SWYNEX Implement Menu and Validation (Inventory Billing CLI - Task 3)

## Overview
An interactive C command-line menu application that loads typed inventory records (`item_id`, `name`, `quantity`, `unit_price`, `stock`) from CSV, displays exact integer-cent invoice totals, updates item quantities with **strict input validation** (rejecting malformed quantities), and persists updated records back to CSV.

> **Note:** All input datasets (`practice-data.csv`) are synthetic practice data provided by SWYNEX Technologies.

## Tools & Setup
- **Language:** C (C90/C99 compatible)
- **Compiler / IDE:** GCC / Dev-C++ on Windows
- **Build & Run:**
  ```bash
  gcc menu_app.c -o menu_app
  ./menu_app practice-data.csv
  
