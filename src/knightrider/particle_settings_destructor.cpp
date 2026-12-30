// The deleting destructor of the settings of a particle system, as it is likely; the names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

struct CUnkMenuValue;
struct CUnkSelfDeleting;

// Emptying frees the row, so there is nothing else to do; it is a call, only declared here.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

// Emptying frees the row, so there is nothing else to do; it is a call, only declared here.
template <>
class DaviArray<CDaviRCPtr<CUnkSelfDeleting> > {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

// A shared object that is released in place, with its count set to -1 first.
class CUnkMarkedHeld {
public:
    virtual ~CUnkMarkedHeld();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkMarkedHeldRef {
    ~CUnkMarkedHeldRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkMarkedHeld* m_object;
};

class CUnkSettingsOfParticles : public CDaviObjectVirtual {
public:
    CUnkSettingsOfParticles();

    int m_unk0x04;
    CUnkMarkedHeldRef m_first;                                  // 0x08
    int m_unk0x0c[2];
    CUnkMarkedHeldRef m_second;                                 // 0x14
    int m_unk0x18;
    DaviArray<CDaviRCPtr<CUnkSelfDeleting> > m_emitters;   // 0x1c
    CDaviRCPtr<CDaviRC> m_third;                           // 0x28
    CUnkMarkedHeldRef m_fourth;                                 // 0x2c
    CDaviRCPtr<CDaviRC> m_fifth;                           // 0x30
    CUnkMarkedHeldRef m_sixth;                                  // 0x34
    int m_unk0x38[11];
    DaviArray<CUnkMenuValue> m_colours;                    // 0x64
    int m_unk0x70[13];
    DaviArray<CUnkMenuValue> m_sizes;                      // 0xa4
};

// SYNTHETIC: KNIGHTRIDER 0x004f62c0
// CUnkSettingsOfParticles::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkSettingsOfParticles::CUnkSettingsOfParticles()
{
}
