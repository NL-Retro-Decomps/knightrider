// A menu control letting go of what it holds. CDaviMenuControlInteractive is the game's name (from its RTTI);
// the rest is ours.

#include "davi_array.h"

class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release();
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

struct CUnkHeldControlRc {
    void Empty()
    {
        CDaviRC* object = m_object;
        if (object) {
            object->Release();
        }
        m_object = 0;
    }

    CDaviRC* m_object;
};

struct CUnkAttachedPtr {
    ~CUnkAttachedPtr();

    void Empty()
    {
        CDaviRC* object = m_object;
        if (object) {
            object->Release();
        }
        m_object = 0;
    }

    CDaviRC* m_object;
};

class CDaviGameObject {
public:
    void Unk0x004b7330(); // davi_menu_node.cpp

    char m_unk0x00[0xc4];
};

class CDaviMenuControlInteractive : public CDaviGameObject {
public:
    void Unk0x00491fe0();

    CDaviRC* m_unk0xc4;
    DaviArray<CUnkAttachedPtr> m_unk0xc8;
    CUnkHeldControlRc m_unk0xd4;
    int m_unk0xd8;
};

// FUNCTION: KNIGHTRIDER 0x00491fe0
void CDaviMenuControlInteractive::Unk0x00491fe0()
{
    m_unk0xd4.Empty();
    m_unk0xd8 = 0;
    for (int i = 0; i < m_unk0xc8.Count(); i++) {
        m_unk0xc8[i].Empty();
    }
    m_unk0xc8.Clear(false);
    CDaviRC* object = m_unk0xc4;
    if (object) {
        if (--object->m_refs == 0) {
            object->DeleteThis();
        }
    }
    m_unk0xc4 = 0;
    Unk0x004b7330();
}
