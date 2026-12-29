#ifndef VEHICLE_SIRENE_ADAPTER_H
#define VEHICLE_SIRENE_ADAPTER_H

// The class names are the game's (from its RTTI). The other names are ours.

#include "davi_rc.h"
#include "davi_string.h"

struct CUnkSireneCounted { // name guessed
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkSireneInner { // name guessed
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkSireneCounted* m_unk0x04;      // 0x04
};

class CUnkSireneOuter { // name guessed
public:
    virtual ~CUnkSireneOuter(); // vtable+0x00

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs;                // 0x04
    CUnkSireneInner* m_unk0x08; // 0x08
};

class CUnkSirenePtr { // name guessed
public:
    CUnkSirenePtr() : m_object(0) {}
    CUnkSirenePtr(CUnkSireneOuter* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSirenePtr()
    {
        if (m_object) {
            CUnkSireneInner* inner = m_object->m_unk0x08;
            if (inner) {
                if (inner->m_unk0x04) {
                    if (inner->m_unk0x04->m_refs - 1 == 1) {
                        inner->Unk0x00(inner->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSireneOuter* m_object; // 0x00
};

// SYNTHETIC: KNIGHTRIDER 0x00514b10
// CVehicleSireneAdapter::`scalar deleting destructor'
// VTABLE: KNIGHTRIDER 0x00615340
class CVehicleSireneAdapter : public CDaviRC {
public:
    CVehicleSireneAdapter(const DaviString& p_name);
    virtual ~CVehicleSireneAdapter() {} // vtable+0x00

    DaviString m_name; // 0x08
    bool m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    CUnkSirenePtr m_unk0x1c; // 0x1c
};

#endif
