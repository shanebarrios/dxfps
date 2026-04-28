#include "Core/Input.h"
#include "Core/Common.h"
#include "Lib/Math.h" // TODO: move basic storage vecs out of this header
#include "Platform/Platform.h"
#include <cstring>

namespace Input
{
static constexpr usize KeyCount = static_cast<usize>(KeyCode::Max);

struct InputState
{
    KeyState keys[KeyCount];
    int mouseDeltaX;
    int mouseDeltaY;
};

static InputState sCurState;
static InputState sPrevState;

void UpdateKeyState(KeyCode code, KeyState state)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KeyCount);

    sCurState.keys[i] = state;
}

void UpdateMouseDelta(int dx, int dy)
{
    sCurState.mouseDeltaX += dx;
    sCurState.mouseDeltaY += dy;
}

void Frame()
{
    std::memcpy(&sPrevState, &sCurState, sizeof(InputState));
    sCurState.mouseDeltaX = 0;
    sCurState.mouseDeltaY = 0;
}

bool32 IsPressed(KeyCode code)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KeyCount);
    return sCurState.keys[i] == KeyState::Pressed;
}

KeyState GetKeyState(KeyCode code)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KeyCount);
    return sCurState.keys[i];
}

void Reset()
{
    memset(&sCurState, 0, sizeof(sCurState));
    memset(&sPrevState, 0, sizeof(sPrevState));
}

int GetDeltaMouseX()
{
    return sCurState.mouseDeltaX;
}

int GetDeltaMouseY()
{
    return sCurState.mouseDeltaY;
}
} // namespace Input
