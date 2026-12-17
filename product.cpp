#include "Product.h"

Product::Product(int id, string n, string c, int p, int s)
{
    productID = id;
    name = n;
    category = c;
    price = p;
    stock = s;
}

int Product::getProductID()
{
    return productID;
}

string Product::getName()
{
    return name;
}

string Product::getCategory()
{
    return category;
}

int Product::getPrice()
{
    return price;
}

int Product::getStock()
{
    return stock;
}

void Product::setName(string n)
{
    name = n;
}

void Product::setCategory(string c)
{
    category = c;
}

void Product::setPrice(int p)
{
    price = p;
}

void Product::setStock(int s)
{
    stock = s;
}
