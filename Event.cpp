
#include "Event.h"
//deep copy

// Default constructor
Event::Event()
{
    eventType = '\0';
    timestamp = 0;

    customerType = '\0';
    customerID = 0;

    cartSize = 0;
    productIDs = nullptr;
    quantities = nullptr;

    productID = 0;
    productName = "";
    category = "";
    price = 0;
    stock = 0;

    quantity = 0;
    searchName = "";
    sortKey = '\0';
    sortOrder = '\0';
}

// Copy constructor
Event::Event(const Event& other)
{
    eventType = other.eventType;
    timestamp = other.timestamp;

    customerType = other.customerType;
    customerID = other.customerID;

    cartSize = 0;
    productIDs = nullptr;
    quantities = nullptr;

    productID = other.productID;
    productName = other.productName;
    category = other.category;
    price = other.price;
    stock = other.stock;

    quantity = other.quantity;
    searchName = other.searchName;
    sortKey = other.sortKey;
    sortOrder = other.sortOrder;

    setCart(other.cartSize, other.productIDs, other.quantities);
}

// Assignment operator
Event& Event::operator=(const Event& other)
{
    if (this != &other)
    {
        delete[] productIDs;
        delete[] quantities;

        productIDs = nullptr;
        quantities = nullptr;
        cartSize = 0;

        eventType = other.eventType;
        timestamp = other.timestamp;

        customerType = other.customerType;
        customerID = other.customerID;

        productID = other.productID;
        productName = other.productName;
        category = other.category;
        price = other.price;
        stock = other.stock;

        quantity = other.quantity;
        searchName = other.searchName;
        sortKey = other.sortKey;
        sortOrder = other.sortOrder;

        setCart(other.cartSize, other.productIDs, other.quantities);
    }

    return *this;
}

// Destructor
Event::~Event()
{
    delete[] productIDs;
    delete[] quantities;
}

// Set customer cart
void Event::setCart(int size, int ids[], int qty[])
{
    delete[] productIDs;
    delete[] quantities;

    productIDs = nullptr;
    quantities = nullptr;
    cartSize = 0;

    if (size <= 0)
        return;

    cartSize = size;

    productIDs = new int[cartSize];
    quantities = new int[cartSize];

    for (int i = 0; i < cartSize; i++)
    {
        productIDs[i] = ids[i];
        quantities[i] = qty[i];
    }
}
