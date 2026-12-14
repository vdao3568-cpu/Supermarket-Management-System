#ifndef SUPERMARKET_H
#define SUPERMARKET_H

#include "CategoryTree.h"
#include "CustomerQueue.h"
#include "ProductHashTable.h"
#include "ProductList.h"
#include "ScannedItemStack.h"
#include "StoreGraph.h"
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

/**
 * Name: Supermarket
 * Class: Supermarket
 * Data Structure Type: Object-oriented management class containing multiple
 *                       data structures
 * Purpose: Controls the interactive supermarket program, including products,
 *          inventory, customers, scanning, checkout, categories, and paths.
 * Members: Product milk, Product bread, Product apples, Product cereal,
 *           ProductList productList, ProductHashTable productTable,
 *           CategoryTree categories, CustomerQueue customers,
 *           ScannedItemStack scannedItems, StoreGraph storeMap,
 *           double cartTotal, initializeProducts(), initializeCategories(),
 *           displayProducts(), scanProduct(), undoScan(), checkout(), run(),
 *           addProduct(), DefaultStoreMap()
 */
class Supermarket {
private:
    Product milk;
    Product bread;
    Product apples;
    Product cereal;

    ProductList productList;
    ProductHashTable productTable;
    CategoryTree categories;
    CustomerQueue customers;
    ScannedItemStack scannedItems;
    StoreGraph storeMap;
    double cartTotal = 0.0;

    void initializeProducts() {
        addProduct(milk);
        addProduct(bread);
        addProduct(apples);
        addProduct(cereal);
    }

    void initializeCategories() {
        categories.addCategory("Supermarket", "Food");
        categories.addCategory("Supermarket", "Checkout");
        categories.addCategory("Food", "Dairy");
        categories.addCategory("Food", "Bakery");
        categories.addCategory("Food", "Produce");
        categories.addCategory("Food", "Pantry");
    }

    void displayProducts() const {
        cout << "\nAvailable products:\n";

        for (const Product& product : productList.getProducts()) {
            const Product* current =
                productTable.findProduct(product.getBarcode());

            if (current != nullptr) {
                current->display();
                cout << '\n';
            }
        }
    }

    int readInteger(const string& prompt) const {
        int value;

        while (true) {
            cout << prompt;

            if (cin >> value) {
                return value;
            }

            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');
        }
    }

    void scanProduct() {
        int barcode =
            readInteger("Enter the product barcode to scan: ");

        Product* product = productTable.findProduct(barcode);

        if (product == nullptr) {
            cout << "Product not found.\n";
            return;
        }

        if (!productTable.sellOne(barcode) ||
            !productList.sellOne(barcode)) {

            productTable.restockOne(barcode);
            cout << "That product is out of stock.\n";
            return;
        }

        scannedItems.scanItem(*product);
        cartTotal += product->getPrice();

        cout << "Added "
                  << product->getName()
                  << " to the cart.\n";
    }

    void undoScan() {
        Product removed(0, "", "", 0.0, 0);

        if (!scannedItems.undoLastItem(removed)) {
            cout << "There are no scanned items to undo.\n";
            return;
        }

        productTable.restockOne(removed.getBarcode());
        productList.restockOne(removed.getBarcode());
        cartTotal -= removed.getPrice();

        std::cout << "Removed "
                  << removed.getName()
                  << " from the cart.\n";
    }

    void checkout() {
        if (scannedItems.empty()) {
            cout << "The cart is empty.\n";
            return;
        }

        cout << "\nItems in checkout cart:\n";
        scannedItems.display();

        cout << fixed << setprecision(2)
            << "Checkout total: $"
            << cartTotal << '\n';

        scannedItems.clear();
        cartTotal = 0.0;
    }

    void printMenu() const {
        cout << "\n=== Supermarket Menu ===\n"
                  << "1. Display products\n"
                  << "2. Search for a product\n"
                  << "3. Add customer to checkout queue\n"
                  << "4. Serve next customer\n"
                  << "5. Scan product\n"
                  << "6. Undo last scan\n"
                  << "7. View categories\n"
                  << "8. View store map\n"
                  << "9. Find path through store\n"
                  << "10. Checkout cart\n"
                  << "0. Exit\n";
    }

public:
    Supermarket()
        : milk(1001, "Milk", "Dairy", 3.49, 5),
          bread(1002, "Bread", "Bakery", 2.99, 5),
          apples(1003, "Apples", "Produce", 1.99, 5),
          cereal(1004, "Cereal", "Pantry", 4.49, 5),
          categories("Supermarket") {

        initializeProducts();
        initializeCategories();
        DefaultStoreMap();
    }

    void addProduct(const Product& product) {
        if (productList.addProduct(product)) {
            productTable.addProduct(product);
        }
    }

    void DefaultStoreMap() {
        storeMap.connectLocations("Entrance", "Produce");
        storeMap.connectLocations("Produce", "Dairy");
        storeMap.connectLocations("Dairy", "Bakery");
        storeMap.connectLocations("Bakery", "Pantry");
        storeMap.connectLocations("Pantry", "Checkout");
        storeMap.connectLocations("Entrance", "Checkout");
    }

    void run() {
        int choice;

        do {
            printMenu();
            choice = readInteger("Choose an option: ");

            switch (choice) {
            case 1:
                displayProducts();
                break;

            case 2: {
                int barcode = readInteger("Enter barcode: ");
                const Product* product =
                    productTable.findProduct(barcode);

                if (product == nullptr) {
                    cout << "Product not found.\n";
                } else {
                    product->display();
                    cout << '\n';
                }

                break;
            }

            case 3: {
                string name;

                cout << "Enter customer name: ";
                cin >> name;

                customers.addCustomer(name);
                cout << name
                          << " joined the checkout queue.\n";

                break;
            }

            case 4:
                if (customers.empty()) {
                    cout << "The queue is empty.\n";
                } else {
                    cout << "Serving "
                              << customers.serveNextCustomer()
                              << ".\n";
                }

                break;

            case 5:
                scanProduct();
                break;

            case 6:
                undoScan();
                break;

            case 7:
                categories.display();
                break;

            case 8:
                storeMap.displayMap();
                break;

            case 9: {
                string start;
                string destination;

                cout << "\n=== Store Map ===\n";
                storeMap.displayMap();

                cout << "\nStart location: ";
                cin >> start;

                cout << "Destination: ";
                cin >> destination;

                cout << "\nPath:\n";
                storeMap.printShortestPath(start, destination);

                break;
            }

            case 10:
                checkout();
                break;

            case 0:
                cout << "Goodbye.\n";
                break;

            default:
                cout << "Invalid menu option.\n";
            }

        } while (choice != 0);
    }
};

#endif