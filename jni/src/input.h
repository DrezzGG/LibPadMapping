
#pragma once

#include "mapping.h"

#include <vector>
#include <string>
#include <unordered_set>
#include <unordered_map>

namespace PadMapping {

enum class InputState {
    Pressed,
    Held,
    Released
};

struct InputEvent {
    std::string action;
    int buttonId;
    InputState state;
};

class InputProcessor {
public:
    explicit InputProcessor(MappingEngine* mapping = nullptr)
        : mapping_(mapping) {}

    void SetMapping(MappingEngine* mapping) {
        mapping_ = mapping;
        Reset();
    }

    void Reset() {
        previousButtons_.clear();
        currentButtons_.clear();
    }

    void ProcessFrame(
        const std::vector<int>& pressedButtons,
        std::vector<InputEvent>& output
    ) {
        output.clear();

        if (!mapping_) {
            Reset();
            return;
        }

        currentButtons_.clear();

        for (int id : pressedButtons) {
            if (id >= 0) {
                currentButtons_.insert(id);
            }
        }

        // Tombol yang baru ditekan atau masih ditahan.
        for (int id : currentButtons_) {
            const bool wasPressed =
                previousButtons_.find(id) != previousButtons_.end();

            const InputState state = wasPressed
                ? InputState::Held
                : InputState::Pressed;

            AddEvents(id, state, output);
        }

        // Tombol yang baru dilepas.
        for (int id : previousButtons_) {
            if (currentButtons_.find(id) == currentButtons_.end()) {
                AddEvents(id, InputState::Released, output);
            }
        }

        previousButtons_ = currentButtons_;
    }

private:
    MappingEngine* mapping_;

    std::unordered_set<int> previousButtons_;
    std::unordered_set<int> currentButtons_;

    void AddEvents(
        int buttonId,
        InputState state,
        std::vector<InputEvent>& output
    ) const {
        if (!mapping_) return;

        const auto actions =
            mapping_->GetActionsForButton(buttonId);

        for (const auto& action : actions) {
            output.push_back({
                action,
                buttonId,
                state
            });
        }
    }
};

}
// namespace PadMapping
