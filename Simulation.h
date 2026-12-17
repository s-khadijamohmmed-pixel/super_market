
#ifndef SIMULATION_H
#define SIMULATION_H

#include "FileLoader.h"
#include "CustomerOps.h"
#include "CustomerStats.h"

class Simulation
{
private:

    DynamicArray<Counter*>& counters;
    InventoryManager& products;
    EventsList& events;

    SimulationSettings settings;

    DynamicArray<Customer*> allCustomers;
    PriorityQueue<Customer> expressQueue;

    int currentTime;
    int nextEvent;

    void finishCustomers();
    void openCounters();
    void executeEvents();
    void autoEscalateCustomers();
    void assignCustomers();

    void checkIn(Event event);
    void startService(Counter* counter, Customer* customer);

    bool hasWaitingCustomers();
    bool hasCustomersInService();

public:

    Simulation(
        DynamicArray<Counter*>& counters,
        InventoryManager& products,
        EventsList& events,
        SimulationSettings settings
    );

    ~Simulation();

    void run();
    void generateOutput(string filename);
};

#endif
