#include "CategoryTree.h"
#include "CustomerQueue.h"
#include "ProductHashTable.h"
#include "ProductList.h"
#include "ScannedItemStack.h"
#include "StoreGraph.h"
#include <iostream>

using namespace std;

/**
 * Name: main
 * Class: None
 * Data Structure Type: Program entry point
 * Purpose: Tests and demonstrates all supermarket data structure classes.
 * Capabilities: Creates products, adds products to the list and hash table,
 *               organizes categories using the tree, processes customers
 *               using the queue, scans and removes products using the stack,
 *               and finds paths through the store using the graph.
 * Functions: Creates Product objects, ProductList, ProductHashTable,
 *            CategoryTree, CustomerQueue, ScannedItemStack, and StoreGraph
 *            objects; calls their functions; and displays the results.
 */
int main() {
    Product milk(1001, "Milk", "Dairy", 3.49);
    Product bread(1002, "Bread", "Bakery", 2.99);
    Product apples(1003, "Apples", "Produce", 1.99);
    Product cereal(1004, "Cereal", "Pantry", 4.49);

    cout << "=== Product List ===\n";
    ProductList productList;
    productList.addProduct(milk);
    productList.addProduct(bread);
    productList.addProduct(apples);
    productList.addProduct(cereal);
    productList.display();

    cout << "\n=== Product Hash Table ===\n";
    ProductHashTable productTable;
    for (const Product& product : productList.getProducts())
        productTable.addProduct(product);
    if (const Product* product = productTable.findProduct(1003)) {
        cout << "Barcode 1003: ";
        product->display();
        cout << '\n';
    }

    cout << "\n=== Category Tree ===\n";
    CategoryTree categoryTree("Supermarket");
    categoryTree.addCategory("Supermarket", "Food");
    categoryTree.addCategory("Supermarket", "Checkout");
    categoryTree.addCategory("Food", "Dairy");
    categoryTree.addCategory("Food", "Bakery");
    categoryTree.addCategory("Food", "Produce");
    categoryTree.display();

    cout << "\n=== Customer Queue ===\n";
    CustomerQueue customerQueue;
    customerQueue.addCustomer("Alice");
    customerQueue.addCustomer("Bob");
    customerQueue.addCustomer("Carlos");
    while (!customerQueue.empty())
        cout << "Checking out " << customerQueue.serveNextCustomer() << '\n';

    cout << "\n=== Scanned Item Stack ===\n";
    ScannedItemStack scannedItems;
    scannedItems.scanItem(milk);
    scannedItems.scanItem(bread);
    scannedItems.scanItem(cereal);
    Product undone(0, "", "", 0.0);
    if (scannedItems.undoLastItem(undone)) {
        cout << "Undoing: ";
        undone.display();
        cout << '\n';
    }
    cout << "Remaining scanned items: " << scannedItems.size() << '\n';

    cout << "\n=== Store Graph ===\n";
    StoreGraph storeMap;
    storeMap.connectLocations("Entrance", "Produce");
    storeMap.connectLocations("Produce", "Dairy");
    storeMap.connectLocations("Dairy", "Bakery");
    storeMap.connectLocations("Bakery", "Checkout");
    storeMap.connectLocations("Entrance", "Checkout");
    cout << "Shortest path from Entrance to Dairy: ";
    storeMap.printShortestPath("Entrance", "Dairy");

    return 0;
}
