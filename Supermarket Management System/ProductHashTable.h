#ifndef PRODUCT_HASH_TABLE_H
#define PRODUCT_HASH_TABLE_H

#include "Product.h"
#include <unordered_map>

using namespace std;

/**
 * Name: ProductHashTable
 * Class: ProductHashTable
 * Data Structure Type: Hash table
 * Purpose: Stores products by barcode for fast searching and inventory
 *          management.
 * Members: unordered_map<int, Product> products, addProduct(), contains(),
 *          findProduct(), sellOne(), restockOne()
 */
class ProductHashTable {
private:
    unordered_map<int, Product> products;

public:
    bool addProduct(const Product& product) {
        if (products.find(product.getBarcode()) != products.end()) {
            return false;
        }

        products.insert({product.getBarcode(), product});
        return true;
    }

    bool contains(int barcode) const {
        return products.find(barcode) != products.end();
    }

    const Product* findProduct(int barcode) const {
        auto found = products.find(barcode);

        if (found == products.end()) {
            return nullptr;
        }

        return &found->second;
    }

    Product* findProduct(int barcode) {
        auto found = products.find(barcode);

        if (found == products.end()) {
            return nullptr;
        }

        return &found->second;
    }

    bool sellOne(int barcode) {
        Product* product = findProduct(barcode);

        if (product == nullptr) {
            return false;
        }

        return product->removeOneFromInventory();
    }

    bool restockOne(int barcode) {
        Product* product = findProduct(barcode);

        if (product == nullptr) {
            return false;
        }

        product->addToInventory(1);
        return true;
    }
};

#endif