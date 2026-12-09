
#pragma once

#include <string>
#include <algorithm>
#include <cctype>

namespace PadMapping {

struct ButtonInfo {
    const char* name;
    int id;
};

inline constexpr ButtonInfo BUTTONS[] = {
    {"Cross", 0},
    {"Circle", 1},
    {"Square", 2},

#pragma once

#include <string>
#include <cctype>

namespace PadMapping {

struct ButtonInfo {
    const char* name;
    int id;
};

inline constexpr ButtonInfo BUTTONS[] = {
    {"Cross", 0},
    {"Circle", 1},
    {"Square", 2},
    {"Triangle", 3},
    {"Start", 4},
    {"Select", 5},
    {"L1", 6},
    {"R1", 7},
    {"DPadUp", 8},
    {"DPadDown", 9},
    {"DPadLeft", 10},
    {"DPadRight", 11},
    {"L3", 12},
    {"R3", 13},
    {"LSX", 64},
    {"LSY", 65},
    {"RSX", 66},
    {"RSY", 67},
    {"L2", 68},
    {"R2", 69}
};

inline std::string NormalizeButtonName(const std::string& input) {
    std::string result;

    for (unsigned char c : input) {
        if (std::isalnum(c)) {
            result += static_cast<char>(std::tolower(c));
        }
    }

    return result;
}

inline int ButtonNameToId(const std::string& name) {
    const std::string normalized = NormalizeButtonName(name);

    for (const auto& button : BUTTONS) {
        if (NormalizeButtonName(button.name) == normalized) {
            return button.id;
        }
    }

    return -1;
}

inline const char* ButtonIdToName(int id) {
    for (const auto& button : BUTTONS) {
        if (button.id == id) {
            return button.name;
        }
    }

    return "Unknown";
}

inline bool IsValidButton(const std::string& name) {
    return ButtonNameToId(name) >= 0;
}

inline constexpr int BUTTON_COUNT =
    sizeof(BUTTONS) / sizeof(BUTTONS[0]);

} // namespace PadMapping

ic_cast<char>(std::tolower(c));
        }
    }

    return result;
}

inline int ButtonNameToId(const std::string& name) {
    const std::string normalized = NormalizeButtonName(name);

    for (const auto& button : BUTTONS) {
        if (NormalizeButtonName(button.name) == normalized) {
            return button.id;
        }
    }

    return -1;
}

inline const char* ButtonIdToName(int id) {
    for (const auto& button : BUTTONS) {
        if (button.id == id) {
            return button.name;
        }
    }

    return "Unknown";
}

inline bool IsValidButton(const std::string& name) {
    return ButtonNameToId(name) >= 0;
}

inline constexpr int BUTTON_COUNT =
    sizeof(BUTTONS) / sizeof(BUTTONS[0]);

} /
/ namespace PadMapping
