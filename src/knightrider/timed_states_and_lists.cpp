// An object that stays in a state until a test passes, and two lists of owned items. The names are ours.

#include "davi_array.h"

struct CUnkFrameStep {
    float m_seconds;
};

class CUnk0x005326d0 {
public:
    char Unk0x005326d0();
};

class CUnk0x00532700 {
public:
    char Unk0x00532700();
};

class CLeaf0x005326e0 {
public:
    bool Unk0x005326e0();
};

class CUnk0x00532710 {
public:
    bool Unk0x00532710(float p_time);
};

class CUnkMarkedState {
public:
    void Unk0x005327d0();
};

class CUnkPhasedObject {
public:
    virtual void Unk0x00();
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
    virtual void Start(const CUnkFrameStep* p_step);  // 0x54
    virtual void Update(const CUnkFrameStep* p_step); // 0x58

    void Unk0x005325e0(const CUnkFrameStep* p_step);
    void Finish() { reinterpret_cast<CUnkMarkedState*>(this)->Unk0x005327d0(); }
    bool Passed(float p_time) { return reinterpret_cast<CUnk0x00532710*>(this)->Unk0x00532710(p_time); }

    char m_unk0x04[0x10 - 0x04];
    unsigned int m_phase; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x005325e0
void CUnkPhasedObject::Unk0x005325e0(const CUnkFrameStep* p_step)
{
    switch (m_phase) {
    case 0:
        Start(p_step);
        break;
    case 2:
        Update(p_step);
        if (reinterpret_cast<CUnk0x005326d0*>(this)->Unk0x005326d0()) {
            Finish();
        }
        break;
    case 3:
        Update(p_step);
        if (reinterpret_cast<CUnk0x00532700*>(this)->Unk0x00532700()) {
            Finish();
        }
        break;
    case 5:
        Update(p_step);
        if (reinterpret_cast<CLeaf0x005326e0*>(this)->Unk0x005326e0()) {
            Finish();
        }
        break;
    case 4:
        Update(p_step);
        if (Passed(p_step->m_seconds)) {
            Finish();
        }
        break;
    }
}

class CUnkOwnedItem {
public:
    virtual ~CUnkOwnedItem();
};

class CUnkTwoLists {
public:
    void Unk0x004cabd0();

    DaviArray<CUnkOwnedItem*> m_first;  // 0x00
    DaviArray<CUnkOwnedItem*> m_second; // 0x0c
};

// Deletes the items of both lists, those of the second one first.
// FUNCTION: KNIGHTRIDER 0x004cabd0
void CUnkTwoLists::Unk0x004cabd0()
{
    for (int i = m_second.Count(); i > 0; i--) {
        delete m_second[0];
        m_second.Remove(0, 1);
    }
    for (int j = m_first.Count(); j > 0; j--) {
        delete m_first[0];
        m_first.Remove(0, 1);
    }
    m_second.Clear(true);
    m_first.Clear(true);
}
