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
 * Purpose: Stores and displays the supermarket's products in an ordered list.
 * Members: list<Product> products, addProduct(), display(), getProducts()
 */
class ProductList {
private:
    list<Product> products;

public:
    void addProduct(const Product& product) { products.push_back(product); }

    void display() const {
        for (const Product& product : products) {
            product.display();
            cout << '\n';
        }
    }

    const list<Product>& getProducts() const { return products; }
};

#endif
