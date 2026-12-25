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

    int runMode;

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
