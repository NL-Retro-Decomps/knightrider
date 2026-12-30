// The deleting destructor of a road node, as it is likely; the names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

struct IniEntry;

// Emptying frees the row, so there is nothing else to do; it is a call, only declared here.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

class CUnkPlacedPart : public CDaviObjectVirtual {
public:
    char m_unk0x04[0x14];
};

// A shared object that is released in place.
class CUnkPlainHeld {
public:
    virtual ~CUnkPlainHeld();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHeldRef {
    ~CUnkPlainHeldRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainHeld* m_object;
};

class CUnkNodeOfRoad : public CDaviObjectVirtual {
public:
    CUnkNodeOfRoad();

    int m_unk0x04;
    CUnkPlainHeldRef m_owner;         // 0x08
    int m_unk0x0c;
    CUnkPlacedPart m_place;       // 0x10
    DaviArray<int> m_numbers;     // 0x28
    DaviArray<IniEntry*> m_links; // 0x34
};

// SYNTHETIC: KNIGHTRIDER 0x004b3290
// CUnkNodeOfRoad::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkNodeOfRoad::CUnkNodeOfRoad()
{
}
