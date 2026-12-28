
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

    // Keeps active transactions in LIFO order for Undo operations.
    Stack<Transaction*> transactionHistory;

    // BONUS CHANGE:
    // Stores all transactions, including undone transactions.
    DynamicArray<Transaction*> allTransactions;

    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    int currentTime;
    int nextEvent;
    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

    // Existing variables. Kept to avoid breaking other code.
    bool finished;
    bool hasStepped;

    // GUI simulation state.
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
    void generateOutput(std::string filename);

    // GUI control and status.
    bool step();
    bool isDone() const;
    std::string statusText();

    // Existing interface.
    bool isFinished() const;
    int getCurrentTime() const;

    // BONUS CHANGE:
    // Provides transaction history to the GUI.
    DynamicArray<Transaction*>& getAllTransactions();

    // BONUS CHANGE:
    // Provides customer statistics to the GUI.
    CustomerStats getCustomerStatistics();

    // BONUS CHANGE:
    // Returns the number of waiting customers.
    int getWaitingCustomers();

    // BONUS CHANGE:
    // Returns the number of customers currently being served.
    int getInServiceCustomers();

    // BONUS CHANGE:
    // Returns current total revenue.
    double getTotalRevenue();
};

#endif
