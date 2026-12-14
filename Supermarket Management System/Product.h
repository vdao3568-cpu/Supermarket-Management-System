#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

using namespace std;

/**
 * Name: Product
 * Class: Product
 * Data Structure Type: Class / object
 * Purpose: Represents one product sold by the supermarket.
 * Members: int barcode, string name, string category, double price,
 *          int inventory, getBarcode(), getName(), getCategory(),
 *          getPrice(), getInventory(), removeOneFromInventory(),
 *          addToInventory(), display()
 */

class Product {
private:
    int barcode;
    string name;
    string category;
    double price;
    int inventory;

public:
    Product(int barcode,
            const string& name,
            const string& category,
            double price,
            int inventory = 10)
        : barcode(barcode),
          name(name),
          category(category),
          price(price),
          inventory(inventory) {
    }

    int getBarcode() const {
        return barcode;
    }

    string getName() const {
        return name;
    }

    string getCategory() const {
        return category;
    }

    double getPrice() const {
        return price;
    }

    int getInventory() const {
        return inventory;
    }

    bool removeOneFromInventory() {
        if (inventory <= 0) {
            return false;
        }

        inventory--;
        return true;
    }

    void addToInventory(int amount) {
        if (amount > 0) {
            inventory += amount;
        }
    }

    void display() const {
        cout << name << " ($" << price
             << ", barcode " << barcode
             << ", stock " << inventory << ")";
    }

    void displayCartItem() const {
        cout << name << " ($" << price
            << ", barcode " << barcode << ")";
    }
};

#endif