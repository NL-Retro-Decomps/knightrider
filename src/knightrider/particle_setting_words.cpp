// Three settings of particle systems that are one of three words. The words are the game's; the names of the
// functions are ours.

#include "davi_string.h"

#include <string.h>

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004f5a70
DaviString Unk0x004f5a70(int p_value)
{
    switch (p_value) {
    case 2:
        return "ATTACH";
    case 1:
        return "CREATE";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f5ac0
int Unk0x004f5ac0(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f5a70(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004f5b10
DaviString Unk0x004f5b10(int p_value)
{
    switch (p_value) {
    case 2:
        return "DESTROY";
    case 1:
        return "CREATE";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f5b60
int Unk0x004f5b60(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f5b10(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004f63f0
DaviString Unk0x004f63f0(int p_value)
{
    switch (p_value) {
    case 2:
        return "COLORS";
    case 1:
        return "INDEX";
    case 0:
        return "NONE";
    default:
        return "NONE";
    }
}

// FUNCTION: KNIGHTRIDER 0x004f6490
int Unk0x004f6490(const DaviString& p_text)
{
    for (int i = 0; i < 3; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f63f0(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

DaviString Unk0x004f2be0(int p_value);
DaviString Unk0x004f63b0(int p_value);

// FUNCTION: KNIGHTRIDER 0x004f63b0
DaviString Unk0x004f63b0(int p_value)
{
    switch (p_value) {
    case 0:
        return "NONE";
    case 1:
        return "CIRCULAR";
    }
    return "NONE";
}

// FUNCTION: KNIGHTRIDER 0x004f2c60
int Unk0x004f2c60(const DaviString& p_text)
{
    for (int i = 0; i < 4; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f2be0(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004f6440
int Unk0x004f6440(const DaviString& p_text)
{
    for (int i = 0; i < 2; i++) {
        int order = _strcmpi(p_text.Text(), Unk0x004f63b0(i).Text());
        if (order == 0) {
            return i;
        }
    }
    return 0;
}

// A section of an ini file, as far as it is read here.
class IniSection {
public:
    DaviString ReadString(const char* p_key, const DaviString& p_default) const; // ini_file.cpp
};

struct CUnkTextVector {
    float x;
    float y;
    float z;
};

struct CUnkReadPoint {
    void operator=(const CUnkReadPoint& p_other)
    {
        x = p_other.x;
        y = p_other.y;
        z = p_other.z;
    }

    float x;
    float y;
    float z;
};

DaviString Unk0x0048b9f0(const CUnkTextVector& p_vector, int p_precision); // motion_recorder_and_casts.cpp
CUnkReadPoint Unk0x0048ba30(const DaviString& p_text);                     // leaf_methods_three.cpp

class CUnkCallee0x004f2a90 {
public:
    void Unk0x004f2a90(int p_unk);

    char m_unk0x00[8];
    int m_look;                  // 0x08
    int m_up;                    // 0x0c
    CUnkReadPoint m_lookVector;  // 0x10
    CUnkReadPoint m_upVector;    // 0x1c
};

// Reads the directions of the skin.
// FUNCTION: KNIGHTRIDER 0x004f2a90
void CUnkCallee0x004f2a90::Unk0x004f2a90(int p_unk)
{
    const IniSection* section = reinterpret_cast<const IniSection*>(p_unk);
    m_up = Unk0x004f2c60(section->ReadString("SkinUpDirection", Unk0x004f2be0(m_up)));
    m_look = Unk0x004f2c60(section->ReadString("SkinLookDirection", Unk0x004f2be0(m_look)));
    m_upVector = Unk0x0048ba30(
        section->ReadString("SkinUpDirectionVector", Unk0x0048b9f0(*reinterpret_cast<CUnkTextVector*>(&m_upVector), 2)));
    m_lookVector = Unk0x0048ba30(section->ReadString(
        "SkinLookDirectionVector", Unk0x0048b9f0(*reinterpret_cast<CUnkTextVector*>(&m_lookVector), 2)));
}
