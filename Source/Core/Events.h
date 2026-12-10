#pragma once

#include "Lib/Types.h"
#include "Core/Input.h"

enum class EventType
{
    Empty,
    Key,
    MouseMove,
    Focus,
    Resize,
    Quit
};

struct Event
{
    EventType type;
    union {
        struct
        {
            KeyCode code;
            KeyState state;
        } key;
        struct
        {
            int dx;
            int dy;
        } mouseMove;
        struct
        {
            bool32 isFocused;
        } focus;
        struct
        {
            int x;
            int y;
        } resize;
        struct
        {

        } quit;
    };
};

class EventSystem
{
  public:
    static EventSystem& Get()
    {
        extern EventSystem gEventSystem;
        return gEventSystem;
    }

    void Init();

    void Shutdown();

    void HandleEvents();

    Event GetEvent();
    // Returns false if event queue is full
    bool32 QueueEvent(Event event);

    bool32 QueueKeyEvent(KeyCode code, KeyState state)
    {
        return QueueEvent(
            {.type = EventType::Key, .key = {.code = code, .state = state}});
    }

    bool32 QueueMouseMoveEvent(int dx, int dy)
    {
        return QueueEvent(
            {.type = EventType::MouseMove, .mouseMove = {.dx = dx, .dy = dy}});
    }

    bool32 QueueFocusEvent(bool32 isFocused)
    {
        return QueueEvent(
            {.type = EventType::Focus, .focus = {.isFocused = isFocused}});
    }

    bool32 QueueResizeEvent(int x, int y)
    {
        return QueueEvent(
            {.type = EventType::Resize, .resize = {.x = x, .y = y}});
    }

    bool32 QueueQuitEvent()
    {
        return QueueEvent({.type = EventType::Quit, .quit = {}});
    }

  private:
    static constexpr usize MAX_EVENTS = 512;
    static constexpr usize EVENT_INDEX_MASK = MAX_EVENTS - 1;

    Event mEventQueue[MAX_EVENTS];
    u32 mHead;
    u32 mTail;
    bool mDebugUIEnabled = false;
};

inline EventSystem gEventSystem;
