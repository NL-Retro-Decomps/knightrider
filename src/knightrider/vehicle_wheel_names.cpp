// The number of a wheel from its name. That these are wheels: 0x00507230 (driver_and_wheel_methods.cpp) gives the names back for
// the same numbers, and "NO_WHEEL" for any other. The texts are the game's, the names are ours.
// 0x00505540 (vehicle_steps_two.cpp) calls this for each part of a list of names.

#include "davi_string.h"

static inline bool IsName(const DaviString& p_name, const char* p_text)
{
    return strcmpi(p_name.Text(), p_text) == 0;
}

// Takes a number from 0 to 3, or one of the names below in any case. Anything else gives -1.
// Found by trying: with the conditions on the number in one if, and with || between the names, the code differs.
// FUNCTION: KNIGHTRIDER 0x00506f00
int Unk0x00506f00(const DaviString& p_name)
{
    DaviString name(p_name);
    name.TrimRight();
    name.TrimLeft();
    if (name.IsInt()) {
        int number = name.ToInt();
        if (number <= -1) {
            return -1;
        }
        if (number < 4) {
            return number;
        }
        return -1;
    }
    if (IsName(name, "LEFT_FRONT")) {
        return 0;
    }
    if (IsName(name, "LEFTFRONT")) {
        return 0;
    }
    if (IsName(name, "FRONT_LEFT")) {
        return 0;
    }
    if (IsName(name, "FRONTLEFT")) {
        return 0;
    }
    if (IsName(name, "FL")) {
        return 0;
    }
    if (IsName(name, "LF")) {
        return 0;
    }
    if (IsName(name, "LEFT_REAR")) {
        return 2;
    }
    if (IsName(name, "LEFTREAR")) {
        return 2;
    }
    if (IsName(name, "REAR_LEFT")) {
        return 2;
    }
    if (IsName(name, "REARLEFT")) {
        return 2;
    }
    if (IsName(name, "RL")) {
        return 2;
    }
    if (IsName(name, "LR")) {
        return 2;
    }
    if (IsName(name, "RIGHT_FRONT")) {
        return 1;
    }
    if (IsName(name, "RIGHTFRONT")) {
        return 1;
    }
    if (IsName(name, "FRONT_RIGHT")) {
        return 1;
    }
    if (IsName(name, "FRONTRIGHT")) {
        return 1;
    }
    if (IsName(name, "FR")) {
        return 1;
    }
    if (IsName(name, "RF")) {
        return 1;
    }
    if (IsName(name, "RIGHT_REAR")) {
        return 3;
    }
    if (IsName(name, "RIGHTREAR")) {
        return 3;
    }
    if (IsName(name, "REAR_RIGHT")) {
        return 3;
    }
    if (IsName(name, "REARRIGHT")) {
        return 3;
    }
    if (IsName(name, "RR")) {
        return 3;
    }
    return -1;
}
