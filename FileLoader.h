#ifndef FILELOADER_H
#define FILELOADER_H
#include <string>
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

class CountersList;
class ProductCatalogue;

class FileLoader
{
public:

    static bool loadFile(
        string fileName,
        CountersList& counters,
        ProductCatalogue& products,
        EventsList& events,
        SimulationSettings& settings
    );
};

#endif
