
#pragma once

#ifndef EVENTSLIST_H
#define EVENTSLIST_H

#include "Event.h"
#include "DynamicArray.h"

class EventsList
{
private:
    DynamicArray<Event> events;

public:

    // add a new event
    void addEvent(const Event& event);

    // get an event by index
    Event getEvent(int index);

    // get number of events
    int getSize();
};

#endif
