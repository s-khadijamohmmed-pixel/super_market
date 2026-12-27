#include <iostream>
#include "GUI.h"
#include "Simulation.h"

int main() {
    DynamicArray<Counter*> counters;
    InventoryManager products;
    EventsList events;
    SimulationSettings settings;

    bool loaded = FileLoader::loadFile("input.txt", counters, products,
        events, settings);
    if (!loaded)
        std::cout << "Error loading input file (input.txt)." << std::endl;

    if (loaded) {
        Simulation simulation(counters, products, events, settings);

        SimulationControls controls;

        controls.step = [&] { simulation.step(); };
        controls.finished = [&] { return simulation.isDone(); };
        controls.status = [&] { return simulation.statusText(); };

        // BONUS CHANGE:
        // Connect transaction history to TransactionPanel.
        controls.getTransactions = [&]() -> DynamicArray<Transaction*>&{
            return simulation.getAllTransactions();
            };

        // BONUS CHANGE:
        // Connect customer statistics to StatisticsPanel.
        controls.getStatistics = [&] {
            return simulation.getCustomerStatistics();
            };

        // BONUS CHANGE:
        // Connect waiting customers count to StatisticsPanel.
        controls.getWaitingCustomers = [&] {
            return simulation.getWaitingCustomers();
            };

        // BONUS CHANGE:
        // Connect customers currently receiving service.
        controls.getInServiceCustomers = [&] {
            return simulation.getInServiceCustomers();
            };

        // BONUS CHANGE:
        // Connect total revenue to StatisticsPanel.
        controls.getTotalRevenue = [&] {
            return simulation.getTotalRevenue();
            };


        GUI(controls).run();

        // Write the report only if the simulation reached the end
        if (simulation.isDone())
            simulation.generateOutput("output.txt");
    }

    for (int i = 0; i < counters.getSize(); ++i)
        delete counters.get(i);

    return loaded ? 0 : 1;
}