
#ifndef FILELOADER_H
#define FILELOADER_H

#include <string>
#include "DynamicArray.h"
#include "counter code .h"
#include "InventoryManager.h"
#include "EventsList.h"

using namespace std;

struct SimulationSettings
{
    int numberOfCounters;
    int paymentDuration;
    int baggingDuration;
    int expressPerItem;
    int standardPerItem;
    int autoEscalation;
};

class FileLoader
{
public:
    static bool loadFile(
        string fileName,
        DynamicArray<Counter*>& counters,
        InventoryManager& products,
        EventsList& events,
        SimulationSettings& settings
    );
};

#endif
