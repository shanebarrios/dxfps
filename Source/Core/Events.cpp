#include "Core/Events.h"
#include "Graphics/GraphicsDevice.h"
#include "Platform/Platform.h"

void EventSystem::Init() {}

void EventSystem::Shutdown() {}

void EventSystem::HandleEvents()
{
    Platform::PumpEvents();

    Event event;
    extern bool32 gShouldQuit;
    while ((event = GetEvent()).type != EventType::Empty)
    {
        switch (event.type)
        {
        case EventType::Key: {
            Input::UpdateKeyState(event.key.code, event.key.state);
            if (event.key.code == KeyCode::Esc)
                gShouldQuit = true;
        }
        break;
        case EventType::Quit: {
            gShouldQuit = true;
        }
        break;
        case EventType::MouseMove: {
            Input::UpdateMouseDelta(event.mouseMove.dx, event.mouseMove.dy);
        }
        break;
        case EventType::Resize: {
            gGraphicsDevice.ResizeDrawWindow(event.resize.x, event.resize.y);
        }
        break;
        default: break;
        }
    }
}

Event EventSystem::GetEvent()
{
    if (mHead == mTail)
    {
        return Event{};
    }
    const Event event = mEventQueue[mHead];
    mHead = (mHead + 1) & EVENT_INDEX_MASK;
    return event;
}

bool32 EventSystem::QueueEvent(Event event)
{
    const u32 nextTail = (mTail + 1) & EVENT_INDEX_MASK;
    if (nextTail == mHead)
    {
        Platform::DebugPrintf("Event queue full!\n");
        return false;
    }
    mEventQueue[mTail] = event;
    mTail = nextTail;
    return true;
}
