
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

    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;
    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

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
    Simulation(DynamicArray<Counter*>& counters, InventoryManager& products,
        EventsList& events, SimulationSettings settings);
    ~Simulation();

    void run(bool interactive = false);
    void generateOutput(std::string filename);

    // Added for the GUI
    bool step();                    // runs one time step
    bool isDone() const { return done; }
    std::string statusText();

private:
    bool done = false;
    int shownTime = 0;
};

#endif
