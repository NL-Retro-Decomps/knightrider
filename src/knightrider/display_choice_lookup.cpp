// A stored display choice is looked up among the devices: the current choice, with another name and size. The names
// are ours.

#include "davi_string.h"

struct CUnkDisplayChoice {
    DaviString m_name;
    int m_width;  // 0x04
    int m_height; // 0x08
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
    bool m_unk0x0f;
};

int Unk0x00484500(); // trivial_methods.cpp

struct CUnkDisplayMode;

class CUnkDisplay {
public:
    int Unk0x00484db0(const CUnkDisplayMode& p_mode); // display_mode_change.cpp
};

class CUnk0x00484eb0 {
public:
    int Unk0x004852d0(CUnkDisplayChoice* p_choice); // leaf_methods_three.cpp
};

struct CUnkDisplaySettings {
    CUnkDisplayChoice Choice() const { return m_choice; }

    char m_unk0x00[0x394];
    CUnkDisplayChoice m_choice; // 0x394
};

class CUnkWantedDisplay {
public:
    int Unk0x0052dff0();

    DaviString m_name;
    int m_width;  // 0x04
    int m_height; // 0x08
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052dff0
int CUnkWantedDisplay::Unk0x0052dff0()
{
    CUnkDisplayChoice choice;
    choice = reinterpret_cast<CUnkDisplaySettings*>(Unk0x00484500())->Choice();
    choice.m_name = m_name;
    choice.m_width = m_width;
    choice.m_height = m_height;
    return reinterpret_cast<CUnk0x00484eb0*>(Unk0x00484500())->Unk0x004852d0(&choice);
}
#pragma auto_inline(on)

// The same, but only when the first way did not work.
class CUnkPlayingName {
public:
    int Unk0x0052e0e0();

    DaviString m_name;
    int m_width;  // 0x04
    int m_height; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0052e0e0
int CUnkPlayingName::Unk0x0052e0e0()
{
    int result = reinterpret_cast<CUnkWantedDisplay*>(this)->Unk0x0052dff0();
    if (result) {
        return result;
    }
    CUnkDisplayChoice choice;
    choice = reinterpret_cast<CUnkDisplaySettings*>(Unk0x00484500())->Choice();
    choice.m_name = m_name;
    choice.m_width = m_width;
    choice.m_height = m_height;
    return reinterpret_cast<CUnkDisplay*>(Unk0x00484500())->Unk0x00484db0(*reinterpret_cast<CUnkDisplayMode*>(&choice));
}
