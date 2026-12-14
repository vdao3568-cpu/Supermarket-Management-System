#ifndef SCANNED_ITEM_STACK_H
#define SCANNED_ITEM_STACK_H

#include "Product.h"
#include <stack>

using namespace std;

/**
 * Name: ScannedItemStack
 * Class: ScannedItemStack
 * Data Structure Type: Stack, last-in-first-out (LIFO)
 * Purpose: Stores scanned products and allows the last scanned item
 *          to be removed.
 * Members: stack<Product> items, scanItem(), empty(), size(),
 *          undoLastItem(), clear()
 */

class ScannedItemStack {
private:
    stack<Product> items;

public:
    void scanItem(const Product& product) {
        items.push(product);
    }

    bool empty() const {
        return items.empty();
    }

    size_t size() const {
        return items.size();
    }

    bool undoLastItem(Product& removedItem) {
        if (items.empty()) {
            return false;
        }

        removedItem = items.top();
        items.pop();
        return true;
    }

    void clear() {
        while (!items.empty()) {
            items.pop();
        }
    }
    void display() const {
        stack<Product> copy = items;

        while (!copy.empty()) {
            copy.top().displayCartItem();
            cout << '\n';
            copy.pop();
        }
    }
};

#endif