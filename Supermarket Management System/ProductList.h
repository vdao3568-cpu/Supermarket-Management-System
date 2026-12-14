#ifndef PRODUCT_LIST_H
#define PRODUCT_LIST_H

#include "Product.h"
#include <list>
#include <iostream>

using namespace std;

/**
 * Name: ProductList
 * Class: ProductList
 * Data Structure Type: Doubly linked list
 * Purpose: Stores and manages the supermarket's products.
 * Members: list<Product> products, addProduct(), containsBarcode(),
 *          display(), getProducts(), sellOne(), restockOne()
 */

class ProductList {
private:
    list<Product> products;

public:
    bool addProduct(const Product& product) {
        if (containsBarcode(product.getBarcode())) {
            return false;
        }

        products.push_back(product);
        return true;
    }

    bool containsBarcode(int barcode) const {
        for (const Product& product : products) {
            if (product.getBarcode() == barcode) {
                return true;
            }
        }

        return false;
    }

    void display() const {
        for (const Product& product : products) {
            product.display();
            cout << '\n';
        }
    }

    const list<Product>& getProducts() const {
        return products;
    }

    bool sellOne(int barcode) {
        for (Product& product : products) {
            if (product.getBarcode() == barcode) {
                return product.removeOneFromInventory();
            }
        }

        return false;
    }

    bool restockOne(int barcode) {
        for (Product& product : products) {
            if (product.getBarcode() == barcode) {
                product.addToInventory(1);
                return true;
            }
        }

        return false;
    }
};

#endif