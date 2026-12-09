
#pragma once

#include <string>
#include <vector>
#include <unordered_map>

namespace PadMapping {

enum class ControlMode {
    OnFoot,
    InVehicle
};

struct ActionBinding {
    std::string name;
    std::string category;
    std::vector<std::string> buttons;
};

class Config {
public:

#pragma once

#include <string>
#include <vector>
#include <unordered_map>

namespace PadMapping {

enum class ControlMode {
    OnFoot = 0,
    InVehicle = 1
};

struct ActionBinding {
    std::string name;
    std::string category;
    std::vector<std::string> buttons;
};

class Config {
public:
    Config();
    ~Config() = default;

    // File management
    bool Initialize(const std::string& filePath);
    bool Load();
    bool Save() const;
    void CreateDefault();

    // Generic values
    std::string GetString(
        const std::string& section,
        const std::string& key,
        const std::string& fallback = ""
    ) const;

    int GetInt(
        const std::string& section,
        const std::string& key,
        int fallback = 0
    ) const;

    float GetFloat(
        const std::string& section,
        const std::string& key,
        float fallback = 0.0f
    ) const;

    bool GetBool(
        const std::string& section,
        const std::string& key,
        bool fallback = false
    ) const;

    void Set(
        const std::string& section,
        const std::string& key,
        const std::string& value
    );

    // Controller bindings
    void SetBinding(
        ControlMode mode,
        const std::string& action,
        const std::vector<std::string>& buttons
    );

    std::vector<std::string> GetBinding(
        ControlMode mode,
        const std::string& action
    ) const;

    std::vector<ActionBinding> GetActions(
        ControlMode mode
    ) const;

    // Section management
    bool HasSection(const std::string& section) const;

    // Helpers
    static std::string NormalizeButton(const std::string& button);
    static std::string ModeToSection(ControlMode mode);

private:
    using Section = std::unordered_map<std::string, std::string>;

    std::unordered_map<std::string, Section> values;
    std::string path;
    bool initialized = false;

    static std::string Trim(const std::string& value);
    static std::string NormalizeKey(const std::string& key);

    static std::vector<std::string> SplitButtons(
        const std::string& value
    );

    static std::string JoinButtons(
        const std::vector<std::string>& buttons
    );
};

} // namespace PadMapping

     const std::string& key,
        bool fallback = false
    ) const;

    void Set(
        const std::string& section,
        const std::string& key,
        const std::string& value
    );

    void SetBinding(
        ControlMode mode,
        const std::string& action,
        const std::vector<std::string>& buttons
    );

    std::vector<std::string> GetBinding(
        ControlMode mode,
        const std::string& action
    ) const;

    std::vector<ActionBinding> GetActions(ControlMode mode) const;

    bool HasSection(const std::string& section) const;

    static std::string NormalizeButton(const std::string& button);
    static std::string ModeToSection(ControlMode mode);

private:
    using Section = std::unordered_map<std::string, std::string>;

    std::unordered_map<std::string, Section> values;
    std::string path;

    static std::string Trim(const std::string& value);
    static std::string NormalizeKey(const std::string& key);
    static std::vector<std::string> SplitButtons(const std::string& value);
    static std::string JoinButtons(const std::vector<std::string>& buttons);
};

}
