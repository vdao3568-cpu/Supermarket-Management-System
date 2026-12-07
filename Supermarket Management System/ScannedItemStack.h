#ifndef SCANNED_ITEM_STACK_H
#define SCANNED_ITEM_STACK_H

#include "Product.h"
#include <stack>

using namespace std;

/**
 * Name: ScannedItemStack
 * Class: ScannedItemStack
 * Data Structure Type: Stack, last-in-first-out (LIFO)
 * Purpose: Stores recently scanned products and allows the most recent product to be removed when undoing a transaction.
 * Members: stack<Product> items, scanItem(), empty(), size(), undoLastItem()
 */
class ScannedItemStack {
private:
    stack<Product> items;

public:
    void scanItem(const Product& product) { items.push(product); }
    bool empty() const { return items.empty(); }
    size_t size() const { return items.size(); }

    bool undoLastItem(Product& removedItem) {
        if (items.empty()) return false;
        removedItem = items.top();
        items.pop();
        return true;
    }
};

#endif
