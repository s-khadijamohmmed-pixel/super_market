
#include "FileLoader.h"
#include <fstream>

using namespace std;

// Read the simulation settings
bool readSimulationSettings(ifstream& input, SimulationSettings& settings)
{
    input >> settings.numberOfCounters
        >> settings.paymentDuration
        >> settings.baggingDuration
        >> settings.expressPerItem
        >> settings.standardPerItem;

    if (input.fail() || settings.numberOfCounters < 0)
        return false;

    return true;
}

// Read one counter's information
bool readCounterData(
    ifstream& input,
    char& type,
    int& openTime,
    int& breakAfter,
    int& breakDuration)
{
    input >> type >> openTime >> breakAfter >> breakDuration;

    if (input.fail())
        return false;

    if (type != 'E' && type != 'S')
        return false;

    return true;
}

// Read auto escalation value
bool readAutoEscalation(ifstream& input, SimulationSettings& settings)
{
    input >> settings.autoEscalation;

    if (input.fail())
        return false;

    return true;
}

// Read initial number of products
bool readProductsCount(ifstream& input, int& productsCount)
{
    input >> productsCount;

    if (input.fail() || productsCount < 0)
        return false;

    return true;
}

// Read one product's information
bool readProductData(
    ifstream& input,
    int& productID,
    string& productName,
    string& category,
    int& price,
    int& stock)
{
    input >> productID
        >> productName
        >> category
        >> price
        >> stock;

    if (input.fail())
        return false;

    return true;
}

// Read the number of events
bool readEventsCount(ifstream& input, int& eventsCount)
{
    input >> eventsCount;

    if (input.fail() || eventsCount < 0)
        return false;

    return true;
}

// Read a customer check-in event (C)
bool readCustomerEvent(ifstream& input, Event& event)
{
    char customerType;
    int timestamp;
    int customerID;
    int cartSize;

    input >> customerType
        >> timestamp
        >> customerID
        >> cartSize;

    if (input.fail() || cartSize < 0)
        return false;

    if (customerType != 'R' && customerType != 'E')
        return false;

    int* productIDs = nullptr;
    int* quantities = nullptr;

    if (cartSize > 0)
    {
        productIDs = new int[cartSize];
        quantities = new int[cartSize];

        for (int i = 0; i < cartSize; i++)
        {
            input >> productIDs[i] >> quantities[i];

            if (input.fail())
            {
                delete[] productIDs;
                delete[] quantities;
                return false;
            }
        }
    }

    event.eventType = 'C';
    event.customerType = customerType;
    event.timestamp = timestamp;
    event.customerID = customerID;

    event.setCart(cartSize, productIDs, quantities);

    delete[] productIDs;
    delete[] quantities;

    return true;
}

// Read a leave event (L)
bool readLeaveEvent(ifstream& input, Event& event)
{
    input >> event.timestamp >> event.customerID;

    if (input.fail())
        return false;

    event.eventType = 'L';

    return true;
}

// Read an urgent event (U)
bool readUrgentEvent(ifstream& input, Event& event)
{
    input >> event.timestamp >> event.customerID;

    if (input.fail())
        return false;

    event.eventType = 'U';

    return true;
}

// Read an add product event (A)
bool readAddProductEvent(ifstream& input, Event& event)
{
    input >> event.timestamp
        >> event.productID
        >> event.productName
        >> event.category
        >> event.price
        >> event.stock;

    if (input.fail())
        return false;

    event.eventType = 'A';

    return true;
}

// Read a delete product event (D)
bool readDeleteProductEvent(ifstream& input, Event& event)
{
    input >> event.timestamp >> event.productID;

    if (input.fail())
        return false;

    event.eventType = 'D';

    return true;
}

// Read a modify product event (M)
bool readModifyProductEvent(ifstream& input, Event& event)
{
    input >> event.timestamp
        >> event.productID
        >> event.price
        >> event.stock;

    if (input.fail())
        return false;

    event.eventType = 'M';

    return true;
}

// Read a restock product event (R)
bool readRestockProductEvent(ifstream& input, Event& event)
{
    input >> event.timestamp
        >> event.productID
        >> event.quantity;

    if (input.fail())
        return false;

    event.eventType = 'R';

    return true;
}

// Read a find by ID event (F)
bool readFindByIDEvent(ifstream& input, Event& event)
{
    input >> event.timestamp >> event.productID;

    if (input.fail())
        return false;

    event.eventType = 'F';

    return true;
}

// Read a find by name event (G)
bool readFindByNameEvent(ifstream& input, Event& event)
{
    input >> event.timestamp >> event.searchName;

    if (input.fail())
        return false;

    event.eventType = 'G';

    return true;
}

// Read a sort event (O)
bool readSortEvent(ifstream& input, Event& event)
{
    input >> event.timestamp
        >> event.sortKey
        >> event.sortOrder;

    if (input.fail())
        return false;

    event.eventType = 'O';

    return true;
}

// Read an undo event (Z)
bool readUndoEvent(ifstream& input, Event& event)
{
    input >> event.timestamp;

    if (input.fail())
        return false;

    event.eventType = 'Z';

    return true;
}

// Identify and read an event according to its type
bool readEvent(ifstream& input, Event& event)
{
    char eventType;

    input >> eventType;

    if (input.fail())
        return false;

    switch (eventType)
    {
    case 'C':
        return readCustomerEvent(input, event);

    case 'L':
        return readLeaveEvent(input, event);

    case 'U':
        return readUrgentEvent(input, event);

    case 'A':
        return readAddProductEvent(input, event);

    case 'D':
        return readDeleteProductEvent(input, event);

    case 'M':
        return readModifyProductEvent(input, event);

    case 'R':
        return readRestockProductEvent(input, event);

    case 'F':
        return readFindByIDEvent(input, event);

    case 'G':
        return readFindByNameEvent(input, event);

    case 'O':
        return readSortEvent(input, event);

    case 'Z':
        return readUndoEvent(input, event);

    default:
        return false;
    }
}

// Load all data from the input file
bool FileLoader::loadFile(
    string fileName,
    DynamicArray<Counter*>& counters,
    InventoryManager& products,
    EventsList& events,
    SimulationSettings& settings)
{
    ifstream input(fileName);

    if (!input.is_open())
        return false;

    // Step 1: Read simulation settings
    if (!readSimulationSettings(input, settings))
        return false;

    // Step 2: Read and create counters
    for (int i = 0; i < settings.numberOfCounters; i++)
    {
        char type;
        int openTime;
        int breakAfter;
        int breakDuration;

        if (!readCounterData(
            input, type, openTime, breakAfter, breakDuration))
        {
            return false;
        }

        CounterType counterType;
        int serviceSpeed;

        if (type == 'E')
        {
            counterType = CounterType::EXPRESS;
            serviceSpeed = settings.expressPerItem;
        }
        else
        {
            counterType = CounterType::REGULAR;
            serviceSpeed = settings.standardPerItem;
        }

        Counter* newCounter = new Counter(
            i + 1,
            counterType,
            serviceSpeed,
            openTime,
            breakAfter,
            breakDuration
        );

        counters.add(newCounter);
    }

    // Step 3: Read auto escalation value
    if (!readAutoEscalation(input, settings))
        return false;

    // Step 4: Read initial products count
    int productsCount;

    if (!readProductsCount(input, productsCount))
        return false;

    // Step 5: Read and add initial products
    for (int i = 0; i < productsCount; i++)
    {
        int productID;
        string productName;
        string category;
        int price;
        int stock;

        if (!readProductData(
            input, productID, productName, category, price, stock))
        {
            return false;
        }

        Product* newProduct = new Product(
            productID,
            productName,
            category,
            price,
            stock
        );

        if (!products.addProduct(newProduct))
        {
            delete newProduct;
            return false;
        }
    }

    // Step 6: Read events count
    int eventsCount;

    if (!readEventsCount(input, eventsCount))
        return false;

    // Step 7: Read and add events
    for (int i = 0; i < eventsCount; i++)
    {
        Event newEvent;

        if (!readEvent(input, newEvent))
            return false;

        events.addEvent(newEvent);
    }

    input.close();

    return true;
}
