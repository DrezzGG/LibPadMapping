
#pragma once

#include "menu.h"

#include <string>
#include <vector>

namespace PadMapping {

class MenuAPI {
public:
    explicit MenuAPI(SettingsMenu* menu = nullptr)
        : menu_(menu) {}

    void SetMenu(SettingsMenu* menu) {
        menu_ = menu;
    }

    void SetMode(int mode) {
        if (!menu_) return;

        menu_->SetMode(
            mode == 1
                ? ControlMode::InVehicle
                : ControlMode::OnFoot
        );
    }

    int GetGroupCount() const {
        if (!menu_) return 0;

        return static_cast<int>(menu_->GetGroups().size());
    }

    std::string GetGroupName(int index) const {
        if (!menu_ || index < 0) return {};

        const auto groups = menu_->GetGroups();

        if (static_cast<std::size_t>(index) >= groups.size()) {
            return {};
        }

        return groups[index].name;
    }

    int GetActionCount(int groupIndex) const {
        if (!menu_ || groupIndex < 0) return 0;

        const auto groups = menu_->GetGroups();

        if (static_cast<std::size_t>(groupIndex) >= groups.size()) {
            return 0;
        }

        return static_cast<int>(
            groups[groupIndex].actions.size()
        );
    }

    std::string GetActionName(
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

    std::string GetActionBinding(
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

    bool SetActionBinding(
        const std::string& action,
        const std::vector<std::string>& buttons
    ) {
        return menu_ && menu_->ChangeBinding(action, buttons);
    }

private:
    SettingsMenu* menu_
;
};

} // namespace PadMapping
