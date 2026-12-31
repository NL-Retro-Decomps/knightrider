// The start position type's method that reads where a car starts. CDaviGameObjectStartPositionType is the game's
// name; the other names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviGameState;

class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual CDaviRCPtr<CDaviGameState> Unk0xa0(CDaviGameState* p_child);

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(float p_time, bool p_unk);

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    // Takes the node from its parent.
    void Detach()
    {
        if (m_unk0x18) {
            m_unk0x18->Unk0xa0(this);
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkSceneNode* m_unk0x18; // 0x18: its parent
};

class CUnkRefObject {
public:
    virtual ~CUnkRefObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors: they are declared here.
template <>
CDaviRCPtr<CUnkRefObject>::CDaviRCPtr(const CDaviRCPtr<CUnkRefObject>& p_other);

// Where one car starts.
class CUnk0x00501b00 {
public:
    CUnk0x00501b00();
    void Unk0x00501b00(CDaviRCPtr<CUnkRefObject> p_unk, CDaviIniFile* p_file);

    int m_order;                         // 0x00
    DaviString m_car;                    // 0x04
    CDaviRCPtr<CUnkRefObject> m_unk0x08; // 0x08
    int m_unk0x0c;                       // 0x0c
    int m_unk0x10;                       // 0x10
    int m_unk0x14;                       // 0x14
};

class CDaviGameObjectStartPositionType {
public:
    void Unk0x005018c0(CUnk0x00501b00* p_start);
    void* Unk0x005017d0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

private:
    // Private, as in game_object_start_position_type.cpp: the two have to give the same symbol.
    static void Unk0x00501740(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x005017d0
void* CDaviGameObjectStartPositionType::Unk0x005017d0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    CUnk0x00501b00 start;
    start.Unk0x00501b00(reinterpret_cast<CDaviRCPtr<CUnkRefObject>&>(p_state), p_file);
    Unk0x005018c0(&start);
    Unk0x00501740(reinterpret_cast<int>(p_state.Get()));
    p_state->Detach();
    p_state->Unk0x60(-1.0f, true);
    return 0;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00501ad0
CUnk0x00501b00::CUnk0x00501b00()
    : m_order(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
{
}

// STUB: KNIGHTRIDER 0x005018c0
void CDaviGameObjectStartPositionType::Unk0x005018c0(CUnk0x00501b00* p_start)
{
}
#pragma auto_inline(on)

// Counted without the -1 on its release.
class CUnkPlainChild {
public:
    virtual ~CUnkPlainChild();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A node of the scene, as far as the loop below shows it.
class CUnkChildNode {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c();
    virtual void V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88(), V8c();
    virtual void V90(), V94(), V98(), V9c();
    virtual CDaviRCPtr<CUnkPlainChild> Va0(CUnkChildNode* p_child);

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 8];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0xe4 - 0x16];
    CUnkChildNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

#pragma auto_inline(off)
// Marks the node and takes all its children from it.
// FUNCTION: KNIGHTRIDER 0x00501740
void CDaviGameObjectStartPositionType::Unk0x00501740(int p_value)
{
    CUnkChildNode* node = reinterpret_cast<CUnkChildNode*>(p_value);
    unsigned short& flags = node->m_flags;
    flags |= 1;
    for (unsigned int i = 0; i < node->m_childCount; i++) {
        CUnkChildNode* child = node->m_children[i];
        if (child) {
            node->Va0(child);
        }
    }
}
#pragma auto_inline(on)

// Takes the node from its parent; says whether it had one.
// FUNCTION: KNIGHTRIDER 0x0048deb0
bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node)
{
    bool found = false;
    if (p_node->m_unk0x18) {
        p_node->Detach();
        found = true;
    }
    return found;
}

class CUnkChildOwner {
public:
    void Unk0x00605c10();

    char m_unk0x00[0x28];
    CDaviRCPtr<CDaviGameState> m_items[8]; // 0x28
};

// Takes its eight nodes from their parents and lets go of them.
// FUNCTION: KNIGHTRIDER 0x00605c10
void CUnkChildOwner::Unk0x00605c10()
{
    for (int i = 0; i < 8; i++) {
        m_items[i]->m_unk0x18->Unk0xa0(m_items[i].Get());
        m_items[i] = 0;
    }
}
