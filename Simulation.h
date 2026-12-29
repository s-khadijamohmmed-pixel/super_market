
#ifndef SIMULATION_H
#define SIMULATION_H

#include "FileLoader.h"
#include "CustomerOps.h"
#include "CustomerStats.h"
#include "CustomerPrint.h"
#include "transaction.cpp"
#include "stack.cpp"

#include <string>

class Simulation
{
private:
    DynamicArray<Counter*>& counters;
    InventoryManager& products;
    EventsList& events;
    SimulationSettings settings;

    DynamicArray<Customer*> allCustomers;

    PriorityQueue<Customer> expressQueue;
    Queue<Customer> pendingRegularQueue;

    Stack<Transaction*> transactionHistory;
    DynamicArray<Transaction*> allTransactions;

    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;
    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

    bool finished;
    bool hasStepped;

    bool done;
    int shownTime;

    void finishCustomers();
    void openCounters();
    void executeEvents();

    void checkIn(const Event& event);
    void processProductEvent(const Event& event);
    void processSortEvent(const Event& event);

    void distributePendingRegularCustomers();
    void autoEscalateCustomers();
    void assignCustomers();

    void startService(Counter* counter, Customer* customer);
    void createTransaction(Customer* customer);
    void undoTransaction();

    Counter* chooseRegularCounter();

    bool hasWaitingCustomers();
    bool hasCustomersInService();

    void logOperation(const std::string& message);
    void printSnapshot();

public:
    Simulation(
        DynamicArray<Counter*>& counters,
        InventoryManager& products,
        EventsList& events,
        SimulationSettings settings
    );

    ~Simulation();

    void run(bool interactive = false);
    bool step();

    bool isDone() const;
    bool isFinished() const;

    int getCurrentTime() const;
    std::string statusText();

    void generateOutput(std::string filename);

    const DynamicArray<Customer*>& getCustomers() const;
    const DynamicArray<Counter*>& getCounters() const;
    const InventoryManager& getProducts() const;

    DynamicArray<Counter*>& getCounters();
    InventoryManager& getInventory();
    PriorityQueue<Customer>& getExpressQueue();

    DynamicArray<Transaction*>& getAllTransactions();

    CustomerStats getCustomerStatistics();

    int getWaitingCustomers();
    int getInServiceCustomers();
    double getTotalRevenue();
};

#endif
