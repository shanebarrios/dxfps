#pragma once

#include "Core/Common.h"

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

namespace Input
{
void UpdateKeyState(KeyCode code, KeyState state);

void UpdateMouseDelta(int dx, int dy);

void Frame();

bool32 IsPressed(KeyCode code);

KeyState GetKeyState(KeyCode code);

void Reset();

int GetDeltaMouseX();

int GetDeltaMouseY();
} // namespace Input
