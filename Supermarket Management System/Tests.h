#ifndef TESTS_H
#define TESTS_H

#include "CategoryTree.h"
#include "CustomerQueue.h"
#include "ProductHashTable.h"
#include "ProductList.h"
#include "ScannedItemStack.h"
#include "StoreGraph.h"
#include <cassert>
#include <iostream>

using namespace std;

/**
 * Name: Tests
 * Class: None; Tests() is a standalone function
 * Data Structure Type: Automated testing function
 * Purpose: Tests the normal operations and edge cases of all supermarket
 *          data structure classes.
 * Members: Tests(), Product, ProductList, ProductHashTable, CategoryTree,
 *          CustomerQueue, ScannedItemStack, StoreGraph
 */
void Tests() {
    cout << "=== Starting Supermarket Tests ===\n\n";

    Product milk(1001, "Milk", "Dairy", 3.49, 2);
    Product bread(1002, "Bread", "Bakery", 2.99, 1);

    cout << "Testing Product getters...\n";
    assert(milk.getBarcode() == 1001);
    assert(milk.getName() == "Milk");
    assert(milk.getCategory() == "Dairy");
    assert(milk.getPrice() == 3.49);
    assert(milk.getInventory() == 2);
    cout << "Product getters passed.\n\n";

    cout << "Testing ProductList...\n";
    ProductList list;

    assert(list.addProduct(milk));
    assert(!list.addProduct(milk));
    assert(list.containsBarcode(1001));
    assert(list.sellOne(1001));
    assert(list.sellOne(1001));
    assert(!list.sellOne(1001));

    cout << "ProductList tests passed.\n\n";

    cout << "Testing ProductHashTable...\n";
    ProductHashTable table;

    assert(table.addProduct(milk));
    assert(table.findProduct(9999) == nullptr);
    assert(table.contains(1001));

    cout << "ProductHashTable tests passed.\n\n";

    cout << "Testing CategoryTree...\n";
    CategoryTree tree("Supermarket");

    assert(tree.addCategory("Supermarket", "Food"));
    assert(!tree.addCategory("Supermarket", "Food"));
    assert(!tree.addCategory("Missing", "Dairy"));

    cout << "CategoryTree tests passed.\n\n";

    cout << "Testing CustomerQueue...\n";
    CustomerQueue queue;

    assert(queue.empty());
    assert(queue.serveNextCustomer().empty());

    queue.addCustomer("Alice");
    queue.addCustomer("Bob");

    assert(queue.serveNextCustomer() == "Alice");
    assert(queue.serveNextCustomer() == "Bob");
    assert(queue.empty());

    cout << "CustomerQueue tests passed.\n\n";

    cout << "Testing ScannedItemStack...\n";
    ScannedItemStack stack;
    Product removed(0, "", "", 0.0, 0);

    assert(!stack.undoLastItem(removed));

    stack.scanItem(milk);
    stack.scanItem(bread);

    assert(stack.size() == 2);
    assert(stack.undoLastItem(removed));
    assert(removed.getBarcode() == 1002);
    assert(stack.undoLastItem(removed));
    assert(removed.getBarcode() == 1001);
    assert(!stack.undoLastItem(removed));

    cout << "ScannedItemStack tests passed.\n\n";

    cout << "Testing StoreGraph...\n";
    StoreGraph graph;

    graph.connectLocations("Entrance", "Dairy");
    graph.addLocation("Disconnected");

    assert(graph.hasPath("Entrance", "Dairy"));
    assert(!graph.hasPath("Entrance", "Disconnected"));
    assert(!graph.hasPath("Unknown", "Dairy"));

    cout << "StoreGraph tests passed.\n\n";

    cout << "=== All Tests Passed ===\n";
}

#endif