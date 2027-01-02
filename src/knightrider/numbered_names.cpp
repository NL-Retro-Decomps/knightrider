// A list of numbered names, and copying strings to new room. The names are ours.

#include <new.h>

#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

class CUnkNumberedNames {
public:
    void Unk0x0043c070(int p_capacity);

    CUnkNumberedName* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0043c070
void CUnkNumberedNames::Unk0x0043c070(int p_capacity)
{
    CUnkNumberedName* items = (CUnkNumberedName*) operator new(p_capacity * sizeof(CUnkNumberedName));
    CUnkNumberedName* target = items;
    CUnkNumberedName* end = m_items + m_count;
    for (CUnkNumberedName* source = m_items; source != end; target++, source++) {
        new (target) CUnkNumberedName(*source);
        source->~CUnkNumberedName();
    }
    operator delete(m_items);
    m_items = items;
    m_capacity = p_capacity;
}

#pragma auto_inline(off)

// Gives the end of the copy.
// FUNCTION: KNIGHTRIDER 0x004c5c70
DaviString* Unk0x004c5c70(DaviString* p_from, DaviString* p_end, DaviString* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) DaviString(*p_from);
        p_from->~DaviString();
        p_to++;
    }
    return p_to;
}

#pragma auto_inline(on)

// Only as far as the empty pointer needs it.
class CUnkHeld {
public:
    void AddRef();
    void Release();
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // flag_calls.cpp
};

// The class name is that of leaf_getters_50f.cpp, which calls this.
class CLeaf0x0040ddb0 {
public:
    void Unk0x004be9c0(int p_unk1, void* p_name, int p_flag);

    char m_unk0x00[0x14];
    char m_flag;         // 0x14
    DaviString* m_names; // 0x18
    int m_count;         // 0x1c
    int m_capacity;      // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004be9c0
void CLeaf0x0040ddb0::Unk0x004be9c0(int p_unk1, void* p_name, int p_flag)
{
    if (m_count + 1 > m_capacity) {
        int extra = 1;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        DaviString* items = (DaviString*) operator new(capacity * sizeof(DaviString));
        Unk0x004c5c70(m_names, m_names + m_count, items);
        operator delete(m_names);
        m_names = items;
        m_capacity = capacity;
    }
    new (m_names + m_count) DaviString(*static_cast<const DaviString*>(p_name));
    m_count++;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(p_unk1, CDaviRCPtr<CUnkHeld>());
    m_flag = (char) p_flag;
}
