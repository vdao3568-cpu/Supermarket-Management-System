# Supermarket Management System

## Core Program Flow

The program now has two modes:

- Normal mode starts the interactive `Supermarket` program.
- Test mode runs the `Tests()` function when started with `--test`.

The interactive program uses all six required data structures:

- `ProductList` stores supermarket products.
- `ProductHashTable` searches for products by barcode and tracks inventory.
- `CategoryTree` organizes products into categories and subcategories.
- `CustomerQueue` processes customers in first-in-first-out order.
- `ScannedItemStack` stores scanned products and supports undo operations.
- `StoreGraph` represents store locations and finds paths between them.

## Completed Work

- Implemented all six required data structures.
- Organized each structure into its own object-oriented class.
- Placed class implementations inside header files.
- Added inventory tracking to products.
- Added duplicate barcode and duplicate category checks.
- Added an interactive `Supermarket` class and menu.
- Added product searching by barcode.
- Added customer queue operations.
- Added product scanning and undo functionality.
- Added checkout total calculations.
- Added `DefaultStoreMap()` for the default store layout.
- Improved `StoreGraph` to display connected locations.
- Added a separate `Tests()` function for normal and edge-case testing.
- Confirmed that the program compiles and runs successfully.

## Tests and Sample Runs

The test mode checks duplicate products, missing barcodes, out-of-stock
products, invalid and duplicate categories, empty queues, queue order, empty
stacks, multiple undo operations, disconnected graph locations, and unknown
graph locations.

Run the tests with:

    ./supermarket --test

The test run completed successfully with all tests passing.

### What the Tests Check

The `Tests()` function checks:

- Product getter functions
- Adding products to `ProductList`
- Preventing duplicate products
- Selling and restocking products
- Searching for valid and invalid barcodes
- Preventing duplicate categories
- Rejecting invalid category parents
- Customer queue order
- Empty customer queues
- Scanned-item stack operations
- Multiple undo operations
- Empty scanned-item stacks
- Connected graph locations
- Disconnected graph locations
- Unknown graph locations

If all tests pass, the program displays `=== All Tests Passed ===`.

Normal mode was also tested with product display, scanning, undoing a scan,
checkout totals, displaying the store map, and finding a path from Entrance to
Dairy.

The navigation test displayed the store map before asking for locations and
successfully found the path `Entrance -> Produce -> Dairy`.

## User Testing Results

All normal user tests passed:

- Displaying products
- Searching for valid and invalid barcodes
- Adding and serving checkout customers
- Scanning products
- Undoing the most recent scan
- Calculating checkout totals
- Detecting out-of-stock products
- Displaying product categories
- Displaying the store map
- Finding a path through the store
- Rejecting invalid menu options
- Preventing checkout with an empty cart
- Exiting the program normally

Store location names are case-sensitive during path finding. The expected
capitalization is required, such as `Entrance` and `Dairy`.

## Known Issues and Future Improvements

- The program does not save data after it closes.
- The interactive menu does not yet allow users to create new categories.
- Customer names currently accept one word at a time.
- The graph finds paths with the fewest connections, not the shortest physical
  distance.
- The graph displays connections as text rather than a visual map.
- Store location names are currently case-sensitive. Use names such as
  `Entrance` and `Dairy` with the same capitalization used by the map.
- More detailed input validation could be added for all menu operations.

## Compilation and Usage

From the project folder, compile the program with:

    g++ -std=c++17 main.cpp -o supermarket

Start the interactive supermarket with:

    ./supermarket

Run the automated tests with:

    ./supermarket --test

For Microsoft Visual C++:

    cl /std:c++17 /EHsc main.cpp /Fe:supermarket.exe

Run automated tests:

    .\supermarket.exe --test

Start the interactive program:

    .\supermarket.exe