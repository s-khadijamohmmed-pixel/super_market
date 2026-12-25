
#include <iostream>
#include <limits>
#include "Simulation.h"

using namespace std;

int main()
{
    DynamicArray<Counter*> counters;
    InventoryManager products;
    EventsList events;
    SimulationSettings settings;

    int runMode = 0;

    cout << "Choose simulation mode:\n";
    cout << "1. Silent mode\n";
    cout << "2. Interactive console mode\n";
    cout << "Enter choice: ";

    while (!(cin >> runMode) || (runMode != 1 && runMode != 2))
    {
        cout << "Invalid choice. Enter 1 for Silent or 2 for Interactive: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!FileLoader::loadFile(
        "input.txt",
        counters,
        products,
        events,
        settings))
    {
        cout << "Error loading input file." << endl;
        for (int i = 0; i < counters.getSize(); ++i)
            delete counters.get(i);
        return 1;
    }

    {
        Simulation simulation(
            counters,
            products,
            events,
            settings
        );

        simulation.run(runMode == 2);

        simulation.generateOutput("output.txt");
    }

    for (int i = 0; i < counters.getSize(); i++)
        delete counters.get(i);

    cout << "Simulation completed." << endl;

    return 0;
}
