
#pragma once

#include "config.h"

#include <string>
#include <vector>

namespace PadMapping {

struct SettingGroup {
    std::string name;
    std::vector<std::string> actions;
};

inline const std::vector<SettingGroup>& GetOnFootGroups() {
    static const std::vector<SettingGroup> groups = {
        {
            "Movement",
            {"sprint", "jump", "crouch", "ped_move_x", "ped_move_y"}
        },
        {
            "Combat & Weapons",
            {
                "attack", "alt_attack", "block",
                "next_weapon", "prev_weapon",
                "swap_weapons_and_purchase",
                "weapon_zoom_in", "weapon_zoom_out"
            }
        },
        {
            "Camera",
            {
                "look_x", "look_y", "ped_look_back",
                "enter_and_exit_targeting",
                "next_target", "prev_target"
            }
        },
        {
            "Interaction",
            {"phone", "drop_item", "grab", "kiss"}
        },
        {
            "Menu & HUD",
            {
                "radar", "vital_stats", "waypoint_blip",
                "map_zoom_in", "map_zoom_out",
                "mission_start_and_cancel",
                "mission_start_and_cancel_vigilante",
                "skip_cutscene", "replay", "accept", "cancel",
                "menu_down", "menu_up", "menu_left",
                "menu_right", "menu_accept", "menu_back", "menu_map"
            }
        },
        {
            "Gang Commands",
            {
                "gang_recruit", "gang_ignore",
                "gang_follow", "gang_hold_position"
            }
        },
        {
            "Mini-games",
            {
                "basketball_shoot", "arcade_button",
                "arcade_power_off", "arcade_reset",
                "arcade_joystick", "gym_action",
                "gym_easier_level", "gym_harder_level",
                "black_jack_split", "black_jack_double",
                "black_jack_hit", "black_jack_stand",
                "place_bet", "remove_bet",
                "rhythm_up", "rhythm_down",
                "rhythm_left", "rhythm_right",
                "dancing_up", "dancing_down",
                "dancing_left", "dancing_right",
                "ight", "t"
            }
        },
        {
            "Cover",
            {"take_cover_left", "take_cover_right"}
        }
    };

    return groups;
}

inline const std::vector<SettingGroup>& GetInVehicleGroups() {
    static const std::vector<SettingGroup> groups = {
        {
            "Driving",
            {
                "enter_car", "accelerate", "brake",
                "handbrake", "horn", "nitro",
                "bunny_hop", "stinger", "vehicle_attack"
            }
        },
        {
            "Steering & Camera",
            {
                "vehicle_steer_x", "vehicle_steer_y",
                "vehicle_steer_left", "vehicle_steer_right",
                "vehicle_look_left", "vehicle_look_right",
                "vehicle_look_back",
                "camera_closer", "camera_farther"
            }
        },
        {
            "Vehicle Extras",
            {
                "auto_hydraulics", "lock_hydraulics",
                "vehicle_bomb", "turret_left", "turret_right",
                "magnet", "helicopter_magnet_up",
                "helicopter_magnet_down",
                "crane_up", "crane_down", "drop_crane",
                "toggle_landing_gear"
            }
        },
        {
            "Aircraft Controls",
            {
                "flight_ascend", "flight_descend",
                "flight_primary_attack", "flight_secondary_attack",
                "flight_alt_left", "flight_alt_right",
                "flight_alt_up", "flight_alt_down"
            }
        },
        {
            "Radio",
            {"radio_prev_station", "radio_next_station"}
        }
    };

    return groups;
}

inline const std::vector<SettingGroup>& GetSettingGroups(
    ControlMode mode
) {
    return mode == ControlMode::InVehicle
        ? GetInVehicleGroups()
        : GetOnFootGroups();
}

} // namespace PadMapping
