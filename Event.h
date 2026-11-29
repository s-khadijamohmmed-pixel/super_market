#pragma once

#ifndef EVENT_H
#define EVENT_H
#include <string>
using namespace std;

class Event
{
public:

    // event information
    char eventType;
    int timestamp;

    // customer information
    char customerType;
    int customerID;

    // customer cart
    int cartSize;
    int* productIDs;
    int* quantities;

    // product information
    int productID;
    string productName;
    string category;
    double price;
    int stock;

    // other event information
    int quantity;
    string searchName;
    char sortKey;
    char sortOrder;

    // constructors
    Event();
    Event(const Event& other);

    // assignment operator
    Event& operator=(const Event& other);

    // destructor
    ~Event();

    // set customer cart
    void setCart(int size, int ids[], int qty[]);
};

#endif
