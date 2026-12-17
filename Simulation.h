
#ifndef SIMULATION_H
#define SIMULATION_H

#include "FileLoader.h"
#include "CustomerOps.h"
#include "CustomerStats.h"

#include "transaction.cpp"
#include "stack.cpp"

#include <string>
#include <fstream>
#include <sstream>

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

    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

    
    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;

    void finishCustomers();
    void checkIn(const Event& event);
    void startService(Counter* counter, Customer* customer);


    void openCounters();
    void assignCustomers();
    void distributePendingRegularCustomers();
    Counter* chooseRegularCounter();

    void executeEvents();
    void processProductEvent(const Event& event);
    void processSortEvent(const Event& event);

    void autoEscalateCustomers();
    void createTransaction(Customer* customer);
    void undoTransaction();

    bool hasWaitingCustomers();
    bool hasCustomersInService();

    void logOperation(const std::string& message);

public:

    Simulation(
        DynamicArray<Counter*>& counters,
        InventoryManager& products,
        EventsList& events,
        SimulationSettings settings
    );

    ~Simulation();

    void run();

    void generateOutput(std::string filename);
};

#endif
