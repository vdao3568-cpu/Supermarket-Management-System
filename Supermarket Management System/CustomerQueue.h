#ifndef CUSTOMER_QUEUE_H
#define CUSTOMER_QUEUE_H

#include <queue>
#include <string>

using namespace std;

/**
 * Name: CustomerQueue
 * Class: CustomerQueue
 * Data Structure Type: Queue, first-in-first-out (FIFO)
 * Purpose: Stores customers waiting to check out in the order they arrived.
 * Members: queue<string> customers, addCustomer(), empty(), serveNextCustomer()
 */
class CustomerQueue {
private:
    queue<string> customers;

public:
    void addCustomer(const string& name) { customers.push(name); }
    bool empty() const { return customers.empty(); }

    string serveNextCustomer() {
        if (customers.empty()) return "";
        string customer = customers.front();
        customers.pop();
        return customer;
    }
};

#endif
