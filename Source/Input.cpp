#include "Input.h"
#include "Common.h"
#include "Math.h" // TODO: move basic storage vecs out of this header
#include <string.h>
#include "Platform.h"

namespace Input
{
static constexpr usize KEY_COUNT = static_cast<usize>(KeyCode::Max);

struct InputState
{
    KeyState keys[KEY_COUNT];
    Vec2i mouseDelta;
};

static InputState sCurState;
static InputState sPrevState;

void UpdateKeyState(KeyCode code, KeyState state)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KEY_COUNT);

    sCurState.keys[i] = state;
}

void UpdateMouseDelta(int dx, int dy)
{
    sCurState.mouseDelta.x += dx;
    sCurState.mouseDelta.y += dy;
}

void Frame()
{
    memcpy(&sPrevState, &sCurState, sizeof(InputState));
    sCurState.mouseDelta.x = 0;
    sCurState.mouseDelta.y = 0;
}

bool32 IsPressed(KeyCode code)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KEY_COUNT);
    return sCurState.keys[i] == KeyState::Pressed;
}

KeyState GetKeyState(KeyCode code)
{
    const usize i = static_cast<usize>(code);
    ASSERT(i < KEY_COUNT);
    return sCurState.keys[i];
}

void Reset()
{
    memset(&sCurState, 0, sizeof(sCurState));
    memset(&sPrevState, 0, sizeof(sPrevState));
}

int GetDeltaMouseX()
{
    return sCurState.mouseDelta.x;
}

int GetDeltaMouseY()
{
    return sCurState.mouseDelta.y;
}
} // namespace Input
