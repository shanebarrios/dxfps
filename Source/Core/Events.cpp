#include "Core/Events.h"
#include "Core/Engine.h"
#include "Core/Logger.h"
#include "Core/Window.h"
#include "Graphics/Renderer.h"

#include "imgui.h"
#include "imgui_impl_win32.h"

void EventSystem::Init() {}

void EventSystem::Shutdown() {}

void EventSystem::HandleEvents()
{
    Platform::PumpEvents();

    Event event;

    bool mouseIntercept = false;
    bool keyIntercept = false;
    if (ImGui::GetCurrentContext() != nullptr)
    {
        ImGuiIO& imguiIO = ImGui::GetIO();
        mouseIntercept = mDebugUIEnabled && imguiIO.WantCaptureMouse;
        keyIntercept = mDebugUIEnabled && imguiIO.WantCaptureKeyboard;
    }

    while ((event = GetEvent()).type != EventType::Empty)
    {
        switch (event.type)
        {
        case EventType::Key: {
            if (event.key.code == KeyCode::Esc)
            {
                Engine::Quit();
            }
            else if (event.key.state == KeyState::Pressed && event.key.code == KeyCode::T)
            {
                if (mDebugUIEnabled)
                {
                    gMainWindow.SetCursorMode(CursorMode::Hidden);
                    gRenderer.ToggleDebugUI(false);
                }
                else
                {
                    gMainWindow.SetCursorMode(CursorMode::Visible);
                    gRenderer.ToggleDebugUI(true);
                }
                mDebugUIEnabled = !mDebugUIEnabled;
            }
            else if (!keyIntercept)
            {
                Input::UpdateKeyState(event.key.code, event.key.state);
            }
        }
        break;
        case EventType::Quit: {
            Engine::Quit();
        }
        break;
        case EventType::MouseMove: {
            if (!mouseIntercept)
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
