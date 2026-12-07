#ifndef PRODUCT_HASH_TABLE_H
#define PRODUCT_HASH_TABLE_H

#include "Product.h"
#include <unordered_map>

using namespace std;

/**
 * Name: ProductHashTable
 * Class: ProductHashTable
 * Data Structure Type: Hash table
 * Purpose: Stores products by barcode for fast product searching and lookup.
 * Members: unordered_map<int, Product> products, addProduct(), contains(), findProduct()
 */
class ProductHashTable {
private:
    unordered_map<int, Product> products;

public:
    void addProduct(const Product& product) {
        products.insert_or_assign(product.getBarcode(), product);
    }

    bool contains(int barcode) const {
        return products.find(barcode) != products.end();
    }

    const Product* findProduct(int barcode) const {
        auto found = products.find(barcode);
        return found == products.end() ? nullptr : &found->second;
    }
};

#endif
