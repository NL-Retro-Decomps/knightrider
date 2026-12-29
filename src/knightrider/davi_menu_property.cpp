// The class name CDaviMenuProperty is the game's (from its template names). The other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The menu property of a counted font pointer. The game's class is
// CDaviMenuProperty<CDaviRCPtr<CDaviNiFont>>; this placeholder holds only
// the one known function until its other functions are matched. // name guessed
class Unk0x004a7dc0Property {
public:
    bool Unk0x004a7dc0(CDaviRC* p_obj);
};

// Releases a counted object: deletes it when its last reference goes. name guessed
// FUNCTION: KNIGHTRIDER 0x004a7dc0
bool Unk0x004a7dc0Property::Unk0x004a7dc0(CDaviRC* p_obj)
{
    if (p_obj) {
        p_obj->Release();
    }
    return true;
}

// A counted object of the menu system: deleted when its last reference goes.
// name guessed
class Unk0x004a82b0Counted {
public:
    virtual ~Unk0x004a82b0Counted() {}
    int m_refs; // 0x04
};

// The menu property object. name guessed: only this one function of the class
// is known, so the class is a placeholder until its other functions are matched.
class Unk0x004a82b0Property {
public:
    bool Unk0x004a82b0(Unk0x004a82b0Counted* p_obj);
};

// The node the property holds: counted, deleted when its last reference goes. name guessed
class NiNode {
public:
    virtual ~NiNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwner;

class CUnkFirstBase {
    int m_unk0x00;
};

class CUnkSecondBase {
    int m_unk0x00;
};

class CUnkTarget : public CUnkFirstBase, public CUnkSecondBase {};

// A listener called through a pointer to a member function. name guessed
class CUnkDelegate : public CDaviRC {
public:
    void Call(CUnkOwner* p_owner)
    {
        if (m_target && m_method) {
            (m_target->*m_method)(p_owner);
        }
    }

    void (CUnkTarget::*m_method)(CUnkOwner*); // 0x08
    CUnkTarget* m_target;                     // 0x10
};

// The menu property of a node. name guessed: only this one function of the class
// is known, so the class is a placeholder until its other functions are matched.
class CUnkProperty0x4a8210 : public CDaviRC {
public:
    void Unk0x4a8210();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CDaviRCPtr<NiNode> m_value;   // 0x2c
    CDaviRCPtr<NiNode> m_initial; // 0x30
};

// Tells the listeners, then takes the initial value. name guessed
// FUNCTION: KNIGHTRIDER 0x004a8210
void CUnkProperty0x4a8210::Unk0x4a8210()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

// Releases a counted object: deletes it when its last reference goes. name guessed
// FUNCTION: KNIGHTRIDER 0x004a82b0
bool Unk0x004a82b0Property::Unk0x004a82b0(Unk0x004a82b0Counted* p_obj)
{
    if (p_obj) {
        if (--p_obj->m_refs == 0) {
            delete p_obj;
        }
    }
    return true;
}