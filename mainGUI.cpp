
#include <iostream>
#include "GUI.h"
#include "Simulation.h"

int main()
{
    DynamicArray<Counter*> counters;
    InventoryManager products;
    EventsList events;
    SimulationSettings settings;

    bool loaded = FileLoader::loadFile(
        "input.txt",
        counters,
        products,
        events,
        settings
    );

    if (!loaded)
    {
        std::cout << "Error loading input file (input.txt)." << std::endl;
    }
    else
    {
        Simulation simulation(counters, products, events, settings);

        SimulationControls controls;

        controls.step = [&]()
        {
            simulation.step();
        };

        controls.finished = [&]()
        {
            return simulation.isDone();
        };

        controls.status = [&]()
        {
            return simulation.statusText();
        };

        controls.getTransactions = [&]() -> DynamicArray<Transaction*>&
        {
            return simulation.getAllTransactions();
        };

        controls.getStatistics = [&]()
        {
            return simulation.getCustomerStatistics();
        };

        controls.getWaitingCustomers = [&]()
        {
            return simulation.getWaitingCustomers();
        };

        controls.getInServiceCustomers = [&]()
        {
            return simulation.getInServiceCustomers();
        };

        controls.getTotalRevenue = [&]()
        {
            return simulation.getTotalRevenue();
        };

        controls.getCounters = [&]() -> DynamicArray<Counter*>&
        {
            return simulation.getCounters();
        };

        controls.getExpressQueue = [&]() -> PriorityQueue<Customer>&
        {
            return simulation.getExpressQueue();
        };

        controls.getInventory = [&]() -> InventoryManager&
        {
            return simulation.getInventory();
        };

        GUI gui(controls);
        gui.run();

        if (simulation.isDone())
        {
            simulation.generateOutput("output.txt");
        }
    }

    for (int i = 0; i < counters.getSize(); i++)
    {
        delete counters.get(i);
    }

    return loaded ? 0 : 1;
}
