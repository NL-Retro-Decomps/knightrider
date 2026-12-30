// The end of a shadow. All the names here are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

void Unk0x00606be0(); // shared_pair.cpp

class CUnkShadowChild {
public:
    virtual ~CUnkShadowChild();
};

class CUnkHolderOfParts {
public:
    ~CUnkHolderOfParts(); // leaf_methods_three.cpp
};

// The list of the children, which gives its memory back to the game's own allocator.
class CUnkChildList {
public:
    ~CUnkChildList()
    {
        Give(m_items, m_capacity);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    static void Give(CUnkShadowChild** const& p_items, int p_capacity)
    {
        DaviMemory::Get()->Free(p_items, p_capacity * sizeof(CUnkShadowChild*));
    }

    CUnkShadowChild** m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

class CUnkShadow {
public:
    ~CUnkShadow();

    char m_unk0x00[0x28];
    CDaviRCPtr<CDaviRC> m_refs[8];         // 0x28
    int m_unk0x48;                         // 0x48
    CUnkChildList m_children;              // 0x4c
    CUnkHolderOfParts* m_parts[32];        // 0x58
    char m_unk0xd8[0x258 - 0xd8];
    CDaviRCPtr<CDaviRC> m_last; // 0x258
};

// FUNCTION: KNIGHTRIDER 0x006058b0
CUnkShadow::~CUnkShadow()
{
    Unk0x00606be0();
    for (int i = 0; i < m_children.m_count; i++) {
        if (m_children.m_items[i]) {
            delete m_children.m_items[i];
        }
    }
    for (int j = 0; j < 32; j++) {
        if (m_parts[j]) {
            delete m_parts[j];
        }
    }
}
