
#pragma once

#include "menu.h"

#include <string>
#include <vector>

#if defined(__GNUC__)
#define PAD_MENU_EXPORT __attribute__((visibility("default")))
#else
#define PAD_MENU_EXPORT
#endif

namespace PadMapping {

class MenuAPI {
public:
    explicit MenuAPI(SettingsMenu* menu = nullptr)
        : menu_(menu) {}

    void SetMenu(SettingsMenu* menu);
    void SetMode(int mode);

    int GetGroupCount() const;
    std::string GetGroupName(int index) const;

    int GetActionCount(int groupIndex) const;

    std::string GetActionName(
        int groupIndex,
        int actionIndex
    ) const;

    std::string GetActionBinding(
        int groupIndex,
        int actionIndex
    ) const;

    bool SetActionBinding(
        const std::string& action,
        const std::vector<std::string>& buttons
    );

private:
    SettingsMenu* menu_;
};

} // namespace PadMapping

extern "C" {

PAD_MENU_EXPORT void PadMapping_MenuInitialize(
    PadMapping::SettingsMenu* menu
);

PAD_MENU_EXPORT void PadMapping_MenuSetMode(int mode);

PAD_MENU_EXPORT int PadMapping_MenuGetGroupCount();

PAD_MENU_EXPORT int PadMapping_MenuGetGroupName(
    int index,
    char* output,
    unsigned int outputSize
);

PAD_MENU_EXPORT int PadMapping_MenuGetActionCount(
    int groupIndex
);

PAD_MENU_EXPORT int PadMapping_MenuGetActionName(
    int groupIndex,
    int actionIndex,
    char* output,
    unsigned int outputSize
);

PAD_MENU_EXPORT int PadMapping_MenuGetActionBinding(
    int groupIndex,
    int actionIndex,
    char* output,
    unsigned int outputSize
);

PAD_MENU_EXPORT int PadMapping_MenuSetActionBinding(
    const char* action,
    const char* buttons
);

PAD_MENU_EXPORT void PadMapping_MenuShutdown();

}
