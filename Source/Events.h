#pragma once

#include "Common.h"

enum class KeyCode
{
    LMouse = 0x01,
    RMouse,
    Ctrl = 0x11,
    Esc = 0x1B,
    Space = 0x20,
    A = 'A',
    B,
    C,
    D,
    E,
    F,
    G,
    H,
    I,
    J,
    K,
    L,
    M,
    N,
    O,
    P,
    Q,
    R,
    S,
    T,
    U,
    V,
    W,
    X,
    Y,
    Z,
    Max = 0xFF
};

enum class KeyState
{
    Released,
    Pressed
};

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

Event PollEvent();

bool32 QueueEvent(Event event);

inline bool32 QueueKeyEvent(KeyCode code, KeyState state)
{
    return QueueEvent({
        .type = EventType::Key, .key = {.code = code, .state = state}
    });
}

inline bool32 QueueMouseMoveEvent(int dx, int dy)
{
    return QueueEvent({
        .type = EventType::MouseMove, .mouseMove = {.dx = dx, .dy = dy}
    });
}

inline bool32 QueueFocusEvent(bool32 isFocused)
{
    return QueueEvent(
        {.type = EventType::Focus, .focus = {.isFocused = isFocused}});
}

inline bool32 QueueResizeEvent(int x, int y)
{
    return QueueEvent({
        .type = EventType::Resize, .resize = {.x = x, .y = y}
    });
}

inline bool32 QueueQuitEvent()
{
    return QueueEvent({.type = EventType::Quit, .quit = {}});
}
