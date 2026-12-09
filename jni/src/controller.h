
#pragma once

#include "input.h"
#include "buttons.h"

#include <vector>
#include <unordered_set>
#include <algorithm>

namespace PadMapping {

struct ControllerState {
    std::unordered_set<int> buttons;

    float leftStickX = 0.0f;
    float leftStickY = 0.0f;
    float rightStickX = 0.0f;
    float rightStickY = 0.0f;

    float leftTrigger = 0.0f;
    float rightTrigger = 0.0f;

    bool connected = false;
};

class Controller {
public:
    Controller() = default;

    void Update(const ControllerState& state) {
        previous_ = current_;
        current_ = state;
    }

    void Reset() {
        current_ = ControllerState{};
        previous_ = ControllerState{};
    }

    bool IsConnected() const {
        return current_.connected;
    }

    bool IsButtonPressed(int id) const {
        return current_.buttons.count(id) > 0;
    }

    bool WasButtonPressed(int id) const {
        return previous_.buttons.count(id) > 0;
    }

    bool JustPressed(int id) const {
        return IsButtonPressed(id) && !WasButtonPressed(id);
    }

    bool JustReleased(int id) const {
        return !IsButtonPressed(id) && WasButtonPressed(id);
    }

    float GetAxis(int id) const {
        switch (id) {
            case 64: return current_.leftStickX;
            case 65: return current_.leftStickY;
            case 66: return current_.rightStickX;
            case 67: return current_.rightStickY;
            case 68: return current_.leftTrigger;
            case 69: return current_.rightTrigger;
            default: return 0.0f;
        }
    }

    const ControllerState& GetState() const {
        return current_;
    }

private:
    ControllerState current_;
    ControllerState previous_;
};

} // n
amespace PadMapping
