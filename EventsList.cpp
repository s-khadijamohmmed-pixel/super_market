
#include "EventsList.h"

// Add a new event
void EventsList::addEvent(const Event& event)
{
    events.add(event);
}

// Get an event by index
Event EventsList::getEvent(int index)
{
    if (index < 0 || index >= events.getSize())
        return Event();

    return events.get(index);
}

// Get number of events
int EventsList::getSize()
{
    return events.getSize();
}
