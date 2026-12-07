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
 * Members: int barcode, string name, string category, double price, getBarcode(), getName(), getCategory(), getPrice(), display()
 */
class Product {
private:
    int barcode;
    string name;
    string category;
    double price;

public:
    Product(int barcode, const string& name,
            const string& category, double price)
        : barcode(barcode), name(name), category(category), price(price) {}

    int getBarcode() const { return barcode; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }

    void display() const {
        cout << name << " ($" << price
                  << ", barcode " << barcode << ")";
    }
};

#endif
