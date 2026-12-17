#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

class Product
{
private:
    int productID;
    string name;
    string category;
    int price;
    int stock;

public:
    Product(int id, string n, string c, int p, int s);

    int getProductID();
    string getName();
    string getCategory();
    int getPrice();
    int getStock();

    void setName(string n);
    void setCategory(string c);
    void setPrice(int p);
    void setStock(int s);
};

#endif
