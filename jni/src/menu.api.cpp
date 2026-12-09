
#include "menu_api.h"

#include <mutex>
#include <string>
#include <vector>

namespace {

std::mutex g_menuMutex;
PadMapping::MenuAPI g_api;

void CopyString(
    const std::string& source,
    char* output,
    unsigned int size
) {
    if (!output || size == 0) return;

    const unsigned int count =
        static_cast<unsigned int>(
            source.size() < size - 1
                ? source.size()
                : size - 1
        );

    for (unsigned int i = 0; i < count; ++i) {
        output[i] = source[i];
    }

    output[count] = '\0';
}

std::vector<std::string> ParseButtons(const char* input) {
    std::vector<std::string> result;
    std::string current;

    if (!input) return result;

    for (const char* p = input; ; ++p) {
        if (*p == ',' || *p == '\0') {
            if (!current.empty()) {
                result.push_back(
                    PadMapping::Config::NormalizeButton(current)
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

}

namespace PadMapping {

void MenuAPI::SetMenu(SettingsMenu* menu) {
    menu_ = menu;
}

void MenuAPI::SetMode(int mode) {
    if (!menu_ || (mode != 0 && mode != 1)) return;

    menu_->SetMode(
        mode == 1
            ? ControlMode::InVehicle
            : ControlMode::OnFoot
    );
}

int MenuAPI::GetGroupCount() const {
    return menu_
        ? static_cast<int>(menu_->GetGroups().size())
        : 0;
}

std::string MenuAPI::GetGroupName(int index) const {
    if (!menu_ || index < 0) return {};

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(index) >= groups.size()) {
        return {};
    }

    return groups[index].name;
}

int MenuAPI::GetActionCount(int groupIndex) const {
    if (!menu_ || groupIndex < 0) return 0;

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return 0;
    }

    return static_cast<int>(
        groups[groupIndex].actions.size()
    );
}

std::string MenuAPI::GetActionName(
    int groupIndex,
    int actionIndex
) const {
    if (!menu_ || groupIndex < 0 || actionIndex < 0) {
        return {};
    }

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return {};
    }

    const auto& actions = groups[groupIndex].actions;

    if (static_cast<std::size_t>(actionIndex) >= actions.size()) {
        return {};
    }

    return actions[actionIndex].name;
}

std::string MenuAPI::GetActionBinding(
    int groupIndex,
    int actionIndex
) const {
    if (!menu_ || groupIndex < 0 || actionIndex < 0) {
        return {};
    }

    const auto groups = menu_->GetGroups();

    if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
        return {};
    }

    const auto& actions = groups[groupIndex].actions;

    if (static_cast<std::size_t>(actionIndex) >= actions.size()) {
        return {};
    }

    return actions[actionIndex].binding;
}

bool MenuAPI::SetActionBinding(
    const std::string& action,
    const std::vector<std::string>& buttons
) {
    return menu_ && menu_->ChangeBinding(action, buttons);
}

}

extern "C" {

void PadMapping_MenuInitialize(PadMapping::SettingsMenu* menu) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_api.SetMenu(menu);
}

void PadMapping_MenuSetMode(int mode) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_api.SetMode(mode);
}

int PadMapping_MenuGetGroupCount() {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    return g_api.GetGroupCount();
}

int PadMapping_MenuGetGroupName(
    int index,
    char* output,
    unsigned int outputSize
) {
    if (!output || outputSize == 0) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    const std::string name = g_api.GetGroupName(index);
    if (name.empty()) return 0;

    CopyString(name, output, outputSize);
    return 1;
}

int PadMapping_MenuGetActionCount(int groupIndex) {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    return g_api.GetActionCount(groupIndex);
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
        g_api.GetActionName(groupIndex, actionIndex);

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
        g_api.GetActionBinding(groupIndex, actionIndex);

    CopyString(binding, output, outputSize);
    return 1;
}

int PadMapping_MenuSetActionBinding(
    const char* action,
    const char* buttons
) {
    if (!action || !buttons) return 0;

    std::lock_guard<std::mutex> lock(g_menuMutex);

    return g_api.SetActionBinding(
        action,
        ParseButtons(buttons)
    ) ? 1 : 0;
}

void PadMapping_MenuShutdown() {
    std::lock_guard<std::mutex> lock(g_menuMutex);
    g_api.SetMenu(nullptr);
}

}
