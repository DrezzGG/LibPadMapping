
#pragma once

#include "settings.h"
#include "config.h"

#include <string>
#include <vector>
#include <cstddef>

namespace PadMapping {

struct MenuAction {
    std::string name;
    std::string binding;
};

struct MenuGroup {
    std::string name;
    std::vector<MenuAction> actions;
};

class SettingsMenu {
public:
    explicit SettingsMenu(Config* config = nullptr)
        : config_(config),
          mode_(ControlMode::OnFoot) {}

    void SetConfig(Config* config) {
        config_ = config;
    }

    void SetMode(ControlMode mode) {
        mode_ = mode;
    }

    ControlMode GetMode() const {
        return mode_;
    }

    std::vector<MenuGroup> GetGroups() const {
        std::vector<MenuGroup> result;

        if (!config_) return result;

        const auto& definitions = GetSettingGroups(mode_);

        for (const auto& definition : definitions) {
            MenuGroup group;
            group.name = definition.name;

            for (const auto& action : definition.actions) {
                MenuAction item;
                item.name = action;

                const auto buttons =
                    config_->GetBinding(mode_, action);

                for (std::size_t i = 0; i < buttons.size(); ++i) {
                    if (i > 0) item.binding += ", ";
                    item.binding += buttons[i];
                }

                group.actions.push_back(item);
            }

            result.push_back(group);
        }

        return result;
    }

    bool ChangeBinding(
        const std::string& action,
        const std::vector<std::string>& buttons
    ) {
        if (!config_ || action.empty()) return false;

        config_->SetBinding(mode_, action, buttons);

        return config_->Save();
    }

    std::vector<std::string> GetBinding(
        const std::string& action
    ) const {
        if (!config_) return {};

        return config_->GetBinding(mode_, action);
    }

    bool Save() {
        return config_ && config_->Save();
    }

private:
    Config* config_;
    ControlMode mode_;
};


} // namespace PadMapping
