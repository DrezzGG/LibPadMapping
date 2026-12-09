
#include "menu_api.h"
#include "buttons.h"

#include <mutex>
#include <string>
#include <vector>
#include <cstring>

namespace {

std::mutex g_menuMutex;
PadMapping::MenuAPI g_menuAPI;

void CopyString(
    const std::string& source,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return;

    const std::size_t length =
        source.size() < outputSize - 1
            ? source.size()
            : outputSize - 1;

    std::memcpy(output, source.data(), length);
    output[length] = '\0';
}

std::vector<std::string> ParseButtons(
    const char* input,
    bool& valid
) {
    std::vector<std::string> result;
    valid = true;

    if (!input) {
        valid = false;
        return result;
    }

    std::string current;

    for (const char* p = input; ; ++p) {
        if (*p == ',' || *p == '\0') {
            if (!current.empty()) {
                const int id =
                    PadMapping::ButtonNameToId(current);

                if (id < 0) {
                    valid = false;
                    return {};
                }

                result.emplace_back(
                    PadMapping::ButtonIdToName(id)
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

} // namespace

namespace PadMapping {

void MenuAPI::SetMenu(SettingsMenu* menu) {
    menu_ = menu;
}

void MenuAPI::SetMode(int mode) {
    if (!menu_) return;

    menu_->SetMode(
        mode == 1
            ? ControlMode::InVehicle
            : ControlMode::OnFoot
    );
}

int MenuAPI::GetGroupCount() const {
    if (!menu_) return 0;

    return static_cast<int>(menu_->GetGroups().size());
}

std::string MenuAPI::GetGroupName(int index) const {
    if (!menu_ || index < 0) return "";

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(index) >= groups.size()) {
        return "";
    }

    return groups[static_cast<std::size_t>(index)].name;
}

int MenuAPI::GetActionCount(int groupIndex) const {
    if (!menu_ || groupIndex < 0) return 0;

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return 0;
    }

    return static_cast<int>(
        groups[static_cast<std::size_t>(groupIndex)]
            .actions.size()
    );
}

std::string MenuAPI::GetActionName(
    int groupIndex,
    int actionIndex
) const {
    if (!menu_ || groupIndex < 0 || actionIndex < 0) {
        return "";
    }

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return "";
    }

    const auto& actions =
        groups[static_cast<std::size_t>(groupIndex)].actions;

    if (static_cast<std::size_t>(actionIndex) >= actions.size()) {
        return "";
    }

    return actions[static_cast<std::size_t>(actionIndex)].name;
}

std::string MenuAPI::GetActionBinding(
    int groupIndex,
    int actionIndex
) const {
    if (!menu_ || groupIndex < 0 || actionIndex < 0) {
        return "";
    }

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return "";
    }

    const auto& actions =
        groups[static_cast<std::size_t>(groupIndex)].actions;

    if (static_cast<std::size_t>(actionIndex) >= actions.size()) {
        return "";
    }

    return actions[static_cast<std::size_t>(actionIndex)].binding;
}

bool MenuAPI::SetActionBinding(
    const std::string& action,
    const std::vector<std::string>& buttons
) {
    if (!menu_ || action.empty()) return false;

    return menu_->ChangeBinding(action, buttons);
}

} // namespace PadMapping

extern "C" {

void PadMapping_MenuInitialize(
    PadMapping::SettingsMenu* menu
) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_menuAPI.SetMenu(menu);
}

void PadMapping_MenuSetMode(int mode) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_menuAPI.SetMode(mode);
}

int PadMapping_MenuGetGroupCount() {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    return g_menuAPI.GetGroupCount();
}

int PadMapping_MenuGetGroupName(
    int index,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    const std::string name =
        g_menuAPI.GetGroupName(index);

    if (name.empty()) return 0;

    CopyString(name, output, outputSize);
    return 1;
}

int PadMapping_MenuGetActionCount(int groupIndex) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    return g_menuAPI.GetActionCount(groupIndex);
}

int PadMapping_MenuGetActionName(
    int groupIndex,
    int actionIndex,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    const std::string name =
        g_menuAPI.GetActionName(groupIndex, actionIndex);

    if (name.empty()) return 0;

    CopyString(name, output, outputSize);
    return 1;
}

int PadMapping_MenuGetActionBinding(
    int groupIndex,
    int actionIndex,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    const std::string binding =
        g_menuAPI.GetActionBinding(groupIndex, actionIndex);

    CopyString(binding, output, outputSize);

    // Binding kosong tetap valid.
    return g_menuAPI.GetActionName(
        groupIndex,
        actionIndex
    ).empty() ? 0 : 1;
}

int PadMapping_MenuSetActionBinding(
    const char* action,
    const char* buttons
) {
    if (!action || !*action || !buttons) return 0;

    bool valid = false;

    const auto parsed =
        ParseButtons(buttons, valid);

    if (!valid) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    return g_menuAPI.SetActionBinding(
        action,
        parsed
    ) ? 1 : 0;
}

void PadMapping_MenuShutdown() {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_menuAPI.SetMenu(nullptr);
}

} // extern "C"
