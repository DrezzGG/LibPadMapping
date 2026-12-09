
#include "config.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace PadMapping {

Config::Config() = default;

std::string Config::Trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";

    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::string Config::NormalizeKey(const std::string& key) {
    std::string result;

    for (unsigned char c : key) {
        if (c == ' ' || c == '_') continue;
        result += static_cast<char>(std::tolower(c));
    }

    return result;
}

std::string Config::NormalizeButton(const std::string& button) {
    return NormalizeKey(Trim(button));
}

std::string Config::ModeToSection(ControlMode mode) {
    return mode == ControlMode::OnFoot ? "OnFoot" : "InVehicle";
}

std::vector<std::string> Config::SplitButtons(const std::string& value) {
    std::vector<std::string> result;
    std::stringstream stream(value);
    std::string item;

    while (std::getline(stream, item, ',')) {
        item = Trim(item);
        if (!item.empty()) result.push_back(item);
    }

    return result;
}

std::string Config::JoinButtons(
    const std::vector<std::string>& buttons
) {
    std::string result;

    for (const auto& button : buttons) {
        if (button.empty()) continue;

        if (!result.empty()) result += ", ";
        result += button;
    }

    return result;
}

bool Config::Initialize(const std::string& filePath) {
    path = filePath;

    std::ifstream file(path);
    if (!file.good()) {
        CreateDefault();
        return Save();
    }

    file.close();
    return Load();
}

bool Config::Load() {
    if (path.empty()) return false;

    std::ifstream file(path);
    if (!file.is_open()) return false;

    values.clear();

    std::string line;
    std::string currentSection = "General";

    while (std::getline(file, line)) {
        line = Trim(line);

        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            currentSection = Trim(
                line.substr(1, line.size() - 2)
            );
            continue;
        }

        const auto separator = line.find('=');
        if (separator == std::string::npos) continue;

        std::string key = Trim(line.substr(0, separator));
        std::string value = Trim(line.substr(separator + 1));

        if (!key.empty()) {
            values[currentSection][key] = value;
        }
    }

    return true;
}

bool Config::Save() const {
    if (path.empty()) return false;

    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file.is_open()) return false;

    file << "; PadMapping Configuration\n";
    file << "; Automatically generated native configuration\n\n";

    for (const auto& section : values) {
        file << "[" << section.first << "]\n";

        for (const auto& entry : section.second) {
            file << entry.first << " = "
                 << entry.second << "\n";
        }

        file << "\n";
    }

    return file.good();
}

void Config::CreateDefault() {
    values.clear();

    Set("General", "usb action button swap fix", "0");

    Set("Controller", "Deadzone", "0.15");
    Set("Controller", "Sensitivity", "1.0");
    Set("Controller", "TriggerThreshold", "0.10");

    // ON FOOT: player movement, camera and combat
    const std::string foot[][2] = {
        {"attack", "Circle, R2"},
        {"alt_attack", "R2, Circle"},
        {"block", "Square"},
        {"sprint", "Cross"},
        {"jump", "Square"},
        {"crouch", "L3"},
        {"ped_move_x", "LSX"},
        {"ped_move_y", "LSY"},
        {"look_x", "RSX"},
        {"look_y", "RSY"},
        {"ped_look_back", "R3"},
        {"enter_and_exit_targeting", "L2"},
        {"next_target", ""},
        {"prev_target", ""},
        {"next_weapon", "DPadRight"},
        {"prev_weapon", "DPadLeft"},
        {"swap_weapons_and_purchase", "DPadUp"},
        {"weapon_zoom_in", "R1"},
        {"weapon_zoom_out", "L1"},
        {"take_cover_left", "DPadUp"},
        {"take_cover_right", "DPadDown"},

        // Menu and HUD
        {"radar", ""},
        {"vital_stats", ""},
        {"waypoint_blip", ""},
        {"map_zoom_in", ""},
        {"map_zoom_out", ""},
        {"mission_start_and_cancel", ""},
        {"mission_start_and_cancel_vigilante", ""},
        {"skip_cutscene", ""},
        {"replay", ""},
        {"accept", ""},
        {"cancel", ""},
        {"menu_down", ""},
        {"menu_up", ""},
        {"menu_left", ""},
        {"menu_right", ""},
        {"menu_accept", ""},
        {"menu_back", ""},
        {"menu_map", ""},

        // Gang commands
        {"gang_recruit", ""},
        {"gang_ignore", ""},
        {"gang_follow", ""},
        {"gang_hold_position", ""},

        // Interaction
        {"phone", ""},
        {"drop_item", ""},
        {"grab", ""},
        {"kiss", ""},

        // Mini-games
        {"basketball_shoot", ""},
        {"arcade_button", ""},
        {"arcade_power_off", ""},
        {"arcade_reset", ""},
        {"arcade_joystick", ""},
        {"gym_action", ""},
        {"gym_easier_level", ""},
        {"gym_harder_level", ""},
        {"black_jack_split", ""},
        {"black_jack_double", ""},
        {"black_jack_hit", ""},
        {"black_jack_stand", ""},
        {"place_bet", ""},
        {"remove_bet", ""},
        {"rhythm_up", "DPadUp"},
        {"rhythm_down", "DPadDown"},
        {"rhythm_left", "DPadLeft"},
        {"rhythm_right", "DPadRight"},
        {"dancing_up", ""},
        {"dancing_down", ""},
        {"dancing_left", ""},
        {"dancing_right", ""},
        {"ight", ""},
        {"t", ""}
    };

    for (const auto& item : foot)
        Set("OnFoot", item[0], item[1]);

    // IN VEHICLE: all vehicle types
    const std::string vehicle[][2] = {
        {"enter_car", "Triangle"},
        {"accelerate", "R2"},
        {"brake", "L2"},
        {"handbrake", "Cross"},
        {"horn", "L3"},
        {"nitro", "Square"},
        {"vehicle_steer_x", "LSX"},
        {"vehicle_steer_y", "LSY"},
        {"vehicle_steer_left", ""},
        {"vehicle_steer_right", ""},
        {"vehicle_look_left", "L1"},
        {"vehicle_look_right", "R1"},
        {"vehicle_look_back", "R3"},
        {"camera_closer", ""},
        {"camera_farther", ""},
        {"radio_prev_station", "DPadLeft"},
        {"radio_next_station", "DPadRight"},
        {"bunny_hop", "L1"},
        {"stinger", ""},
        {"vehicle_attack", "Circle"},

        // Vehicle extras
        {"auto_hydraulics", ""},
        {"lock_hydraulics", ""},
        {"vehicle_bomb", ""},
        {"turret_left", "L1"},
        {"turret_right", "R1"},
        {"magnet", ""},
        {"helicopter_magnet_up", ""},
        {"helicopter_magnet_down", ""},
        {"crane_up", ""},
        {"crane_down", ""},
        {"drop_crane", ""},
        {"toggle_landing_gear", "Cross"},

        // Aircraft and helicopter
        {"flight_ascend", ""},
        {"flight_descend", ""},
        {"flight_primary_attack", "Circle"},
        {"flight_secondary_attack", "Square"},
        {"flight_alt_left", ""},
        {"flight_alt_right", ""},
        {"flight_alt_up", ""},
        {"flight_alt_down", ""}
    };

    for (const auto& item : vehicle)
        Set("InVehicle", item[0], item[1]);
}

std::string Config::GetString(
    const std::string& section,
    const std::string& key,
    const std::string& fallback
) const {
    auto s = values.find(section);
    if (s == values.end()) return fallback;

    auto v = s->second.find(key);
    return v == s->second.end() ? fallback : v->second;
}

int Config::GetInt(
    const std::string& section,
    const std::string& key,
    int fallback
) const {
    const std::string value = GetString(section, key);
    if (value.empty()) return fallback;

    char* end = nullptr;
    long parsed = std::strtol(value.c_str(), &end, 10);

    return end == value.c_str() || *end != '\0'
        ? fallback
        : static_cast<int>(parsed);
}

float Config::GetFloat(
    const std::string& section,
    const std::string& key,
    float fallback
) const {
    const std::string value = GetString(section, key);
    if (value.empty()) return fallback;

    char* end = nullptr;
    float parsed = std::strtof(value.c_str(), &end);

    return end == value.c_str() || *end != '\0'
        ? fallback
        : parsed;
}

bool Config::GetBool(
    const std::string& section,
    const std::string& key,
    bool fallback
) const {
    std::string value = NormalizeKey(GetString(section, key));

    if (value == "1" || value == "true" || value == "on")
        return true;

    if (value == "0" || value == "false" || value == "off")
        return false;

    return fallback;
}

void Config::Set(
    const std::string& section,
    const std::string& key,
    const std::string& value
) {
    values[section][key] = value;
}

void Config::SetBinding(
    ControlMode mode,
    const std::string& action,
    const std::vector<std::string>& buttons
) {
    Set(ModeToSection(mode), action, JoinButtons(buttons));
}

std::vector<std::string> Config::GetBinding(
    ControlMode mode,
    const std::string& action
) const {
    return SplitButtons(
        GetString(ModeToSection(mode), action)
    );
}

std::vector<ActionBinding> Config::GetActions(
    ControlMode mode
) const {
    std::vector<ActionBinding> result;
    const std::string section = ModeToSection(mode);

    auto found = values.find(section);
    if (found == values.end()) return result;

    for (const auto& entry : found->second) {
        result.push_back({
            entry.first,
            section,
            SplitButtons(entry.second)
        });
    }

    std::sort(
        result.begin(),
        result.end(),
        [](const ActionBinding& a, const ActionBinding& b) {
            return a.name < b.name;
        }
    );

    return result;
}

bool Config::HasSection(const std::string& section) const {
    return values.find(section) != values.end();
}

}
