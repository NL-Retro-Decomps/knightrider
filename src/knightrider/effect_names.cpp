// Turns the name of a vehicle part or effect into its number. The names looked for are the program's texts.
// The name of the function and what the numbers stand for are not known.

#include "davi_string.h"

// FUNCTION: KNIGHTRIDER 0x0050a850
int Unk0x0050a850(const DaviString& p_name)
{
    if (p_name.Length() != 0) {
        if (p_name.FindNoCase("rearlight", 0) >= 0 || p_name.FindNoCase("rear light", 0) >= 0) {
            return 10;
        }
        if (p_name.FindNoCase("brakelight", 0) >= 0) {
            return 11;
        }
        if (p_name.FindNoCase("nacho", 0) >= 0) {
            return 13;
        }
        if (p_name.FindNoCase("headlight", 0) >= 0) {
            return 12;
        }
        if (p_name.FindNoCase("skidsmoke", 0) >= 0) {
            return 0;
        }
        if (p_name.FindNoCase("watersplash", 0) >= 0) {
            return 2;
        }
        if (p_name.FindNoCase("tarmac", 0) >= 0) {
            return 4;
        }
        if (p_name.FindNoCase("grass", 0) >= 0) {
            return 3;
        }
        if (p_name.FindNoCase("enginefire", 0) >= 0) {
            return 8;
        }
        if (p_name.FindNoCase("enginesmoke", 0) >= 0) {
            return 9;
        }
        if (p_name.FindNoCase("damagesparks", 0) >= 0) {
            return 6;
        }
        if (p_name.FindNoCase("scratchsparks", 0) >= 0) {
            return 7;
        }
        if (p_name.FindNoCase("dust", 0) >= 0) {
            return 5;
        }
        if (p_name.FindNoCase("turbosparks", 0) >= 0) {
            return 1;
        }
        if (p_name.FindNoCase("indicator", 0) >= 0) {
            bool right = p_name.FindNoCase("right", 0) >= 0;
            return right ? 15 : 16;
        }
        if (p_name.FindNoCase("windows", 0) >= 0) {
            return 17;
        }
        if (p_name.FindNoCase("flashlight", 0) >= 0) {
            return 17;
        }
        return 17;
    }
    return 17;
}
