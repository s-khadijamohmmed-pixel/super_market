#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
using namespace std;

class Product
{
private:
    int productID;
    string name;
    string category;
    double price;
    int stock;

public:

    // Constructor
    Product(int id, string n, string c, double p, int s)
    {
        productID = id;
        name = n;
        category = c;
        price = p;
        stock = s;
    }

    // Getters
    int getProductID()
    {
        return productID;
    }

    string getName()
    {
        return name;
    }

    string getCategory()
    {
        return category;
    }

    double getPrice()
    {
        return price;
    }

    int getStock()
    {
        return stock;
    }

    // Setters
    void setName(string n)
    {
        name = n;
    }

    void setCategory(string c)
    {
        category = c;
    }

    void setPrice(double p)
    {
        price = p;
    }

    void setStock(int s)
    {
        stock = s;
    }
};

#endif
