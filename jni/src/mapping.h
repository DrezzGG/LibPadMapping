
#pragma once

#include "config.h"
#include "buttons.h"

#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

namespace PadMapping {

struct MappingResult {
    std::string action;
    int buttonId;
};

class MappingEngine {
public:
    explicit MappingEngine(Config* config = nullptr)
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

    std::vector<MappingResult> GetMappings() const {
        std::vector<MappingResult> results;

        if (!config_) return results;

        const auto actions = config_->GetActions(mode_);

        for (const auto& action : actions) {
            for (const auto& button : action.buttons) {
                const int id = ButtonNameToId(button);

                if (id >= 0) {
                    results.push_back({
                        action.name,
                        id
                    });
                }
            }
        }

        return results;
    }

    std::vector<std::string> GetActionsForButton(int buttonId) const {
        std::vector<std::string> results;

        if (!config_ || buttonId < 0) return results;

        const auto actions = config_->GetActions(mode_);

        for (const auto& action : actions) {
            for (const auto& button : action.buttons) {
                if (ButtonNameToId(button) == buttonId) {
                    results.push_back(action.name);
                    break;
                }
            }
        }

        return results;
    }

    bool IsActionMapped(
        const std::string& actionName,
        int buttonId
    ) const {
        if (!config_ || buttonId < 0) return false;

        const auto buttons = config_->GetBinding(
            mode_,
            actionName
        );

        for (const auto& button : buttons) {
            if (ButtonNameToId(button) == buttonId) {
                return true;
            }
        }

        return false;
    }

private:
    Config* config_;
    ControlMode mode_;
};

} // namespace PadMapping
