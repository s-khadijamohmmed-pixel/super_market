
#include <iostream>
#include "Simulation.h"

using namespace std;

int main()
{
    DynamicArray<Counter*> counters;
    InventoryManager products;
    EventsList events;
    SimulationSettings settings;

    if (!FileLoader::loadFile(
        "input.txt",
        counters,
        products,
        events,
        settings))
    {
        cout << "Error loading input file." << endl;
        return 1;
    }

    {
        Simulation simulation(
            counters,
            products,
            events,
            settings
        );

        simulation.run();

        simulation.generateOutput("output.txt");
    }

    for (int i = 0; i < counters.getSize(); i++)
        delete counters.get(i);

    cout << "Simulation completed." << endl;

    return 0;
}
