// Switching the night view on and off with a button. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// This file of the original calls the destructor of a text itself when the row grows.
template <>
inline void DestroyItem<DaviString>(DaviString* p_item)
{
    p_item->DaviString::~DaviString();
}

// The growth rule as this file of the original has it.
template <>
inline int DaviArray<DaviString>::NextCapacity(int) const
{
    int capacity = m_count + (m_count > 1 ? m_count : 1);
    const int limit = static_cast<int>(0x7fffffff / sizeof(DaviString));
    if (capacity > limit) {
        capacity = limit;
    }
    return capacity;
}

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0(); // wheel_group_queries.cpp
};

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp
};

struct CUnkButtonOwner {
    char m_unk0x00[0x7c];
    CUnkRoundRobinOwnerB m_buttons; // 0x7c
};

struct CUnkButtonSource {
    char m_unk0x00[0x08];
    CUnkButtonOwner* m_owner; // 0x08
};

struct CUnkMessages {
    char m_unk0x00[0x08];
    DaviArray<DaviString> m_lines; // 0x08
};

class CUnkVisionSwitch {
public:
    void Unk0x0042f2f0(CUnkButtonSource* p_source);

    char m_unk0x00[0x3cc];
    bool m_on;      // 0x3cc
    bool m_wasDown; // 0x3cd
    char m_unk0x3ce[0x494 - 0x3ce];
    CUnkMessages* m_messages; // 0x494
};

// FUNCTION: KNIGHTRIDER 0x0042f2f0
void CUnkVisionSwitch::Unk0x0042f2f0(CUnkButtonSource* p_source)
{
    CUnkButtonOwner* owner = p_source->m_owner;
    bool down = reinterpret_cast<CUnkWheelGroups*>(
                    owner->m_buttons.Unk0x004c6f40(0x10).Get())
                    ->Unk0x004c5ff0();
    if ((m_wasDown ^ static_cast<char>(down)) && down) {
        m_on = !m_on;
        if (m_on) {
            m_messages->m_lines.Add("KNIGHT VISION ACTIVATED");
        }
        else {
            m_messages->m_lines.Add("KNIGHT VISION DEACTIVATED");
        }
    }
    m_wasDown = down;
}
