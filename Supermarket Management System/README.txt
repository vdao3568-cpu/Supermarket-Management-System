## Completed Work

- Implemented all six required data structures.
- Organized each structure into its own object-oriented class.
- Placed implementations inside header files.
- Added product, category, customer, scanning, and store navigation functionality.
- Tested the program using sample products, customers, categories, and store locations.
- Confirmed that the program compiles and runs successfully.

## Remaining Work

- Create a separate `Tests()` function to test normal operations and edge cases.
- Create a permanent `Supermarket()` function that accepts user input.
- Make `Supermarket()` interactive and playable.
- Improve `StoreGraph` so it can display the store layout and describe paths more clearly.
- Add `DefaultStoreMap()` to create a default supermarket layout for interactive use.
- Add inventory tracking and checkout calculations.
- Add an interactive menu for managing products, customers, and locations.

## Known Issues

- The program currently uses hard-coded sample data.
- Duplicate products and categories are not prevented.
- The graph finds paths with the fewest connections, not the shortest physical distance.
- Data is not saved after the program closes.
- The program does not yet include a complete automated testing system.
- The current `main()` does not fully test error handling or unusual cases.
- Missing barcodes, invalid category parents, empty stacks, empty queues, and disconnected graph locations have not been tested.
- Multiple undo operations and individual product getter functions have not been fully tested.

## Tests or Sample Runs

- The program was compiled and run successfully.
- Products were added to and displayed from the product list.
- A product was found using its barcode in the hash table.
- Categories were displayed using the category tree.
- Customers were processed in first-in-first-out order.
- The most recently scanned item was removed using the stack.
- A path was found between supermarket locations using the graph.