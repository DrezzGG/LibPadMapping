
#include "config.h"
#include "buttons.h"
#include "mapping.h"
#include "input.h"
#include "controller.h"
#include "settings.h"
#include "menu.h"
#include "menu_api.h"

#include <mutex>
#include <string>
#include <vector>
#include <cstring>
#include <algorithm>

#if defined(__GNUC__)
#define PAD_EXPORT __attribute__((visibility("default")))
#else
#define PAD_EXPORT
#endif

namespace {

constexpr int MAX_CONTROLLER_BUTTONS = 256;

std::mutex g_mutex;

PadMapping::Config g_config;
PadMapping::MappingEngine g_mapping(&g_config);
PadMapping::InputProcessor g_input(&g_mapping);
PadMapping::Controller g_controller;
PadMapping::SettingsMenu g_settingsMenu(&g_config);

bool g_initialized = false;

std::vector<PadMapping::InputEvent> g_events;

PadMapping::ControlMode g_mode =
    PadMapping::ControlMode::OnFoot;

void CopyString(
    const std::string& source,
    char* output,
    unsigned int size
) {
    if (!output || size == 0) return;

    const std::size_t length =
        std::min(source.size(), static_cast<std::size_t>(size - 1));

    std::memcpy(output, source.data(), length);
    output[length] = '\0';
}

PadMapping::ControlMode ConvertMode(int mode) {
    return mode == 1
        ? PadMapping::ControlMode::InVehicle
        : PadMapping::ControlMode::OnFoot;
}

} // namespace

extern "C" {

PAD_EXPORT const char* PadMapping_GetVersion() {
    return "0.2.0";
}

PAD_EXPORT int PadMapping_Initialize(const char* configPath) {
    if (!configPath || !*configPath) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    try {
        if (g_initialized) {
            g_config.Save();
        }

        g_initialized = false;

        if (!g_config.Initialize(configPath)) {
            return 0;
        }

        g_mode = PadMapping::ControlMode::OnFoot;

        g_mapping.SetConfig(&g_config);
        g_mapping.SetMode(g_mode);

        g_input.SetMapping(&g_mapping);
        g_input.Reset();

        g_settingsMenu.SetConfig(&g_config);
        g_settingsMenu.SetMode(g_mode);

        g_controller.Reset();
        g_events.clear();

        PadMapping_MenuInitialize(&g_settingsMenu);
        PadMapping_MenuSetMode(0);

        g_initialized = true;
        return 1;
    } catch (...) {
        g_initialized = false;
        return 0;
    }
}

PAD_EXPORT void PadMapping_Shutdown() {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (g_initialized) {
        g_config.Save();
    }

    PadMapping_MenuShutdown();

    g_input.Reset();
    g_controller.Reset();
    g_events.clear();

    g_initialized = false;
}

PAD_EXPORT int PadMapping_IsInitialized() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_initialized ? 1 : 0;
}

PAD_EXPORT int PadMapping_Save() {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    return g_config.Save() ? 1 : 0;
}

// 0 = OnFoot, 1 = InVehicle.
PAD_EXPORT int PadMapping_SetMode(int mode) {
    if (mode != 0 && mode != 1) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    g_mode = ConvertMode(mode);

    g_mapping.SetMode(g_mode);
    g_settingsMenu.SetMode(g_mode);

    PadMapping_MenuSetMode(mode);

    g_input.Reset();
    g_events.clear();

    return 1;
}

PAD_EXPORT int PadMapping_GetMode() {
    std::lock_guard<std::mutex> lock(g_mutex);

    return g_mode == PadMapping::ControlMode::InVehicle
        ? 1
        : 0;
}

PAD_EXPORT int PadMapping_SetBinding(
    int mode,
    const char* action,
    const char* buttons
) {
    if ((mode != 0 && mode != 1) ||
        !action || !*action || !buttons) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    std::vector<std::string> parsed;
    std::string current;

    for (const char* p = buttons; ; ++p) {
        if (*p == ',' || *p == '\0') {
            if (!current.empty()) {
                const std::string normalized =
                    PadMapping::Config::NormalizeButton(current);

                const int buttonId =
                    PadMapping::ButtonNameToId(normalized);

                if (buttonId >= 0) {
                    parsed.emplace_back(
                        PadMapping::ButtonIdToName(buttonId)
                    );
                }
            }

            current.clear();

            if (*p == '\0') break;
        } else {
            current += *p;
        }
    }

    g_config.SetBinding(
        ConvertMode(mode),
        action,
        parsed
    );

    g_input.Reset();
    g_events.clear();

    return g_config.Save() ? 1 : 0;
}

PAD_EXPORT int PadMapping_GetBinding(
    int mode,
    const char* action,
    char* output,
    unsigned int outputSize
) {
    if ((mode != 0 && mode != 1) ||
        !action || !output || outputSize == 0) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    const auto buttons =
        g_config.GetBinding(ConvertMode(mode), action);

    std::string result;

    for (std::size_t i = 0; i < buttons.size(); ++i) {
        if (i > 0) result += ", ";
        result += buttons[i];
    }

    CopyString(result, output, outputSize);
    return 1;
}

// Update controller state from external input integration.
PAD_EXPORT int PadMapping_UpdateController(
    const int* buttonIds,
    int buttonCount,
    float leftX,
    float leftY,
    float rightX,
    float rightY,
    float leftTrigger,
    float rightTrigger,
    int connected
) {
    if (buttonCount < 0 ||
        buttonCount > MAX_CONTROLLER_BUTTONS ||
        (buttonCount > 0 && !buttonIds)) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    PadMapping::ControllerState state;

    state.connected = connected != 0;

    state.leftStickX = leftX;
    state.leftStickY = leftY;
    state.rightStickX = rightX;
    state.rightStickY = rightY;

    state.leftTrigger = leftTrigger;
    state.rightTrigger = rightTrigger;

    for (int i = 0; i < buttonCount; ++i) {
        if (buttonIds[i] >= 0) {
            state.buttons.insert(buttonIds[i]);
        }
    }

    g_controller.Update(state);
    return 1;
}

// Process one controller input frame.
PAD_EXPORT int PadMapping_ProcessInputFrame(
    const int* buttonIds,
    int buttonCount
) {
    if (buttonCount < 0 ||
        buttonCount > MAX_CONTROLLER_BUTTONS ||
        (buttonCount > 0 && !buttonIds)) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    std::vector<int> buttons;
    buttons.reserve(static_cast<std::size_t>(buttonCount));

    for (int i = 0; i < buttonCount; ++i) {
        if (buttonIds[i] >= 0) {
            buttons.push_back(buttonIds[i]);
        }
    }

    g_input.ProcessFrame(buttons, g_events);

    return static_cast<int>(g_events.size());
}

// Read generated input events.
PAD_EXPORT int PadMapping_GetInputEvent(
    int index,
    char* actionOutput,
    unsigned int actionSize,
    int* buttonId,
    int* state
) {
    if (index < 0) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized ||
        static_cast<std::size_t>(index) >= g_events.size()) {
        return 0;
    }

    const auto& event =
        g_events[static_cast<std::size_t>(index)];

    if (actionOutput && actionSize > 0) {
        CopyString(event.action, actionOutput, actionSize);
    }

    if (buttonId) {
        *buttonId = event.buttonId;
    }

    if (state) {
        *state = static_cast<int>(event.state);
    }

    return 1;
}

PAD_EXPORT int PadMapping_GetControllerConnected() {
    std::lock_guard<std::mutex> lock(g_mutex);

    return g_initialized && g_controller.IsConnected()
        ? 1
        : 0;
}

PAD_EXPORT float PadMapping_GetControllerAxis(int axisId) {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0.0f;

    return g_controller.GetAxis(axisId);
}

} // extern "C"
