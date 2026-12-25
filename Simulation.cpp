
#include "Simulation.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace std;

Simulation::Simulation(DynamicArray<Counter*>& c, InventoryManager& p,
                       EventsList& e, SimulationSettings s)
    : counters(c), products(p), events(e), settings(s),
      currentTime(0), nextEvent(0), transactionsCreated(0),
      transactionsUndone(0), totalRevenue(0.0) {}

Simulation::~Simulation()
{
    for (int i = 0; i < allCustomers.getSize(); ++i)
        delete allCustomers.get(i);

    while (!transactionHistory.isEmpty())
        delete transactionHistory.pop();
}

void Simulation::run(bool interactive)
{
    while (true)
    {
        finishCustomers();
        openCounters();
        distributePendingRegularCustomers();
        executeEvents();
        autoEscalateCustomers();
        assignCustomers();
