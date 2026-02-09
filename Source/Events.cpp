#include "Events.h"
#include "Platform.h"

static constexpr usize MAX_EVENTS = 512;
static constexpr usize EVENT_INDEX_MASK = MAX_EVENTS - 1;

static Event sEvents[MAX_EVENTS];
static usize sHead = 0;
static usize sTail = 0;

Event PollEvent()
{
    if (sHead == sTail)
    {
        return Event{};
    }
    const Event event = sEvents[sHead];
    sHead = (sHead + 1) & EVENT_INDEX_MASK;
    return event;
}

bool32 QueueEvent(Event event)
{
    const usize nextTail = (sTail + 1) & EVENT_INDEX_MASK;
    if (nextTail == sHead)
    {
        Platform::DebugPrintf("Event queue full!\n");
        return false;
    }
    sEvents[sTail] = event;
    sTail = nextTail;
    return true;
}
