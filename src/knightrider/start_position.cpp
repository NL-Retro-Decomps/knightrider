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

// STUB: KNIGHTRIDER 0x00501740
void CDaviGameObjectStartPositionType::Unk0x00501740(int p_value)
{
}

// STUB: KNIGHTRIDER 0x005018c0
void CDaviGameObjectStartPositionType::Unk0x005018c0(CUnk0x00501b00* p_start)
{
}
#pragma auto_inline(on)
