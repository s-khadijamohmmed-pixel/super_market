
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

    // References to the main simulation data
    DynamicArray<Counter*>& counters;
    InventoryManager& products;
    EventsList& events;
    SimulationSettings settings;

    // Customers
    DynamicArray<Customer*> allCustomers;

    // Customer queues
    PriorityQueue<Customer> expressQueue;
    Queue<Customer> pendingRegularQueue;

    // Transaction management
    Stack<Transaction*> transactionHistory;
    DynamicArray<Transaction*> allTransactions;

    // Operation reports
    DynamicArray<std::string> operationLogs;
    DynamicArray<std::string> sortReports;

    // Simulation time and statistics
    int currentTime;
    int nextEvent;
    int transactionsCreated;
    int transactionsUndone;
    double totalRevenue;

    // Simulation state
    bool finished;
    bool hasStepped;

    // GUI state
    bool done;
    int shownTime;

    // Internal simulation functions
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

    // Constructor and destructor
    Simulation(
        DynamicArray<Counter*>& counters,
        InventoryManager& products,
        EventsList& events,
        SimulationSettings settings
    );

    ~Simulation();

    // Simulation execution
    void run(bool interactive = false);

    bool step();

    // Simulation status
    bool isDone() const;
    bool isFinished() const;

    int getCurrentTime() const;

    std::string statusText();

    // Output report
    void generateOutput(std::string filename);

    // Read-only access to simulation data
    const DynamicArray<Customer*>& getCustomers() const;
    const DynamicArray<Counter*>& getCounters() const;

    // Access to inventory
    const InventoryManager& getProducts() const;

    // Transaction information
    DynamicArray<Transaction*>& getAllTransactions();

    // Customer statistics
    CustomerStats getCustomerStatistics();

    // GUI statistics
    int getWaitingCustomers();
    int getInServiceCustomers();
    double getTotalRevenue();
};

#endif
