
#include "config.h"

#include <algorithm>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#if defined(__GNUC__)
#define PAD_EXPORT __attribute__((visibility("default")))
#else
#define PAD_EXPORT
#endif

namespace {

std::mutex g_mutex;
PadMapping::Config g_config;

bool g_initialized = false;
PadMapping::ControlMode g_currentMode =
    PadMapping::ControlMode::OnFoot;

PadMapping::ControlMode ToMode(int mode) {
    return mode == 1
        ? PadMapping::ControlMode::InVehicle
        : PadMapping::ControlMode::OnFoot;
}

bool ValidMode(int mode) {
    return mode == 0 || mode == 1;
}

void CopyString(
    const std::string& source,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return;

    std::strncpy(output, source.c_str(), outputSize - 1);
    output[outputSize - 1] = '\0';
}

std::vector<std::string> ParseButtons(const char* input) {
    std::vector<std::string> result;

    if (!input || !*input) return result;

    std::string current;

    for (const char* p = input; ; ++p) {
        if (*p == ',' || *p == '\0') {
            std::string button = current;

            if (!button.empty()) {
                result.push_back(
                    PadMapping::Config::NormalizeButton(button)
                );
            }

            current.clear();

            if (*p == '\0') break;
        } else {
            current += *p;
        }
    }

    return result;
}

std::string JoinButtons(
    const std::vector<std::string>& buttons
) {
    std::string result;

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (i > 0) result += ", ";
        result += buttons[i];
    }

    return result;
}

} // namespace

extern "C" {

PAD_EXPORT const char* PadMapping_GetVersion() {
    return "0.1.0";
}

// configPath diberikan oleh integrasi mod loader.
PAD_EXPORT int PadMapping_Initialize(const char* configPath) {
    if (!configPath || !*configPath) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    try {
        g_initialized = g_config.Initialize(configPath);

        g_currentMode = PadMapping::ControlMode::OnFoot;

        return g_initialized ? 1 : 0;
    } catch (...) {
        g_initialized = false;
        return 0;
    }
}

PAD_EXPORT void PadMapping_Shutdown() {
    std::lock_guard<std::mutex> lock(g_mutex);

    g_initialized = false;
    g_currentMode = PadMapping::ControlMode::OnFoot;
}

PAD_EXPORT int PadMapping_IsInitialized() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_initialized ? 1 : 0;
}

PAD_EXPORT int PadMapping_Save() {
    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        return g_config.Save() ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

// Mode: 0 = OnFoot, 1 = InVehicle.
PAD_EXPORT int PadMapping_SetMode(int mode) {
    if (!ValidMode(mode)) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    g_currentMode = ToMode(mode);
    return 1;
}

PAD_EXPORT int PadMapping_GetMode() {
    std::lock_guard<std::mutex> lock(g_mutex);

    return g_currentMode ==
        PadMapping::ControlMode::InVehicle ? 1 : 0;
}

PAD_EXPORT int PadMapping_SetBinding(
    int mode,
    const char* action,
    const char* buttons
) {
    if (!ValidMode(mode) || !action || !*action) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        g_config.SetBinding(
            ToMode(mode),
            action,
            ParseButtons(buttons)
        );

        return g_config.Save() ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

PAD_EXPORT int PadMapping_GetBinding(
    int mode,
    const char* action,
    char* output,
    unsigned int outputSize
) {
    if (!ValidMode(mode) || !action || !output || outputSize == 0) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        const auto buttons = g_config.GetBinding(
            ToMode(mode),
            action
        );

        CopyString(JoinButtons(buttons), output, outputSize);
        return 1;
    } catch (...) {
        return 0;
    }
}

PAD_EXPORT int PadMapping_GetActionCount(int mode) {
    if (!ValidMode(mode)) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        return static_cast<int>(
            g_config.GetActions(ToMode(mode)).size()
        );
    } catch (...) {
        return 0;
    }
}

PAD_EXPORT int PadMapping_GetAction(
    int mode,
    int index,
    char* actionOutput,
    unsigned int actionSize,
    char* categoryOutput,
    unsigned int categorySize,
    char* bindingOutput,
    unsigned int bindingSize
) {
    if (!ValidMode(mode) || index < 0) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        const auto actions = g_config.GetActions(ToMode(mode));

        if (static_cast<size_t>(index) >= actions.size()) {
            return 0;
        }

        const auto& item = actions[index];

        CopyString(item.name, actionOutput, actionSize);
        CopyString(item.category, categoryOutput, categorySize);
        CopyString(
            JoinButtons(item.buttons),
            bindingOutput,
            bindingSize
        );

        return 1;
    } catch (...) {
        return 0;
    }
}

PAD_EXPORT int PadMapping_SetInteger(
    const char* section,
    const char* key,
    int value
) {
    if (!section || !key) return 0;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return 0;

    try {
        g_config.Set(section, key, std::to_string(value));
        return g_config.Save() ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

PAD_EXPORT int PadMapping_GetInteger(
    const char* section,
    const char* key,
    int fallback
) {
    if (!section || !key) return fallback;

    std::lock_guard<std::mutex> lock(g_mutex);

    if (!g_initialized) return fallback;

    try {
        return g_config.GetInt(section, key, fallback);
    } catch (...) {
        return fallback;
    }
}

} // extern "C"
