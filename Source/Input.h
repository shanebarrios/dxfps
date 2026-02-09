#pragma once

#include "Events.h"
#include "Utility.h"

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
