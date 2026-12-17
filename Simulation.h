
#ifndef SIMULATION_H
#define SIMULATION_H

#include "FileLoader.h"
#include "CustomerOps.h"
#include "CustomerStats.h"
#include <string>
#include <fstream>

struct TransactionLineRecord
{
    int productID;
    int quantity;
    int unitPrice;
};

struct TransactionRecord
{
    int transactionNumber;
    int customerID;
    int counterID;
    int finishTime;
    int billTotal;
    DynamicArray<TransactionLineRecord> lines;
    Customer* customer;

    TransactionRecord()
        : transactionNumber(0), customerID(0), counterID(0),
          finishTime(0), billTotal(0), customer(nullptr) {}
};

class Simulation
{
private:
    struct TransactionNode
    {
        TransactionRecord* transaction;
        TransactionNode* next;

        TransactionNode(TransactionRecord* t, TransactionNode* n)
            : transaction(t), next(n) {}
    };

    DynamicArray<Counter*>& counters;
    InventoryManager& products;
    EventsList& events;
    SimulationSettings settings;

    DynamicArray<Customer*> allCustomers;
    PriorityQueue<Customer> expressQueue;
    Queue<Customer> pendingRegularQueue;

    TransactionNode* transactionTop;
    int transactionCount;
    int transactionsCreated;
    int transactionsUndone;
    int totalRevenue;

    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;

    void finishCustomers();
    void openCounters();
    void executeEvents();
    void autoEscalateCustomers();
    void assignCustomers();
    void distributePendingRegularCustomers();

    void checkIn(const Event& event);
    void startService(Counter* counter, Customer* customer);
    void createTransaction(Customer* customer);
    void undoTransaction();

    Counter* chooseRegularCounter();

    bool hasWaitingCustomers();
    bool hasCustomersInService();

    void logOperation(const std::string& message);
    void processProductEvent(const Event& event);
    void processSortEvent(const Event& event);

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
