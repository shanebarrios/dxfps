#include "Core/Events.h"
#include "Core/Engine.h"
#include "Core/Logger.h"
#include "Core/Window.h"
#include "Graphics/Renderer.h"

void EventSystem::Init() {}

void EventSystem::Shutdown() {}

void EventSystem::HandleEvents()
{
    Platform::PumpEvents();

    Event event;

    // TODO: Hacky and bad architecture (debug UI integration), but works for
    // now

    while ((event = GetEvent()).type != EventType::Empty)
    {
        switch (event.type)
        {
        case EventType::Key: {
            if (event.key.code == KeyCode::Esc)
            {
                Engine::Quit();
            }
            if (event.key.state == KeyState::Pressed &&
                event.key.code == KeyCode::T)
            {
                if (Engine::IsPaused())
                    Engine::Unpause();
                else
                    Engine::Pause();
            }
            if (!Engine::IsPaused())
                Input::UpdateKeyState(event.key.code, event.key.state);
        }
        break;
        case EventType::Quit: {
            Engine::Quit();
        }
        break;
        case EventType::MouseMove: {
            if (!Engine::IsPaused())
                Input::UpdateMouseDelta(event.mouseMove.dx, event.mouseMove.dy);
        }
        break;
        case EventType::Resize: {
            Engine::Resize(event.resize.x, event.resize.y);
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
        LOG_ERROR("Event queue full!");
        return false;
    }
    mEventQueue[mTail] = event;
    mTail = nextTail;
    return true;
}
