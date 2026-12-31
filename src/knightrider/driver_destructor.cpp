// The deleting destructor of a driver of the graphics, as it is likely; the names are ours.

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

// A shared object that is released in place.
class CUnkPlainHeld {
public:
    virtual ~CUnkPlainHeld();

    __forceinline void Release()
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

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp
};

struct CUnkOwnRef {
    ~CUnkOwnRef()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

class CUnkDriverOfGraphics : public CDaviObjectVirtual {
public:
    CUnkDriverOfGraphics();

    int m_unk0x04;
    DaviArray<IniEntry*> m_entries; // 0x08
    int m_unk0x14[3];
    CUnkOwnRef m_first;             // 0x20
    CUnkOwnRef m_second;            // 0x24
    CUnkPlainHeldRef m_third;           // 0x28
    int m_unk0x2c[14];
    CUnkPlainHeldRef m_fourth;          // 0x64
    CUnkPlainHeldRef m_fifth;           // 0x68
    CUnkPlainHeldRef m_sixth;           // 0x6c
    CUnkPlainHeldRef m_seventh;         // 0x70
    int m_unk0x74[14];
    CUnkPlainHeldRef m_eighth;          // 0xac
};

// SYNTHETIC: KNIGHTRIDER 0x00516910
// CUnkDriverOfGraphics::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkDriverOfGraphics::CUnkDriverOfGraphics()
{
}
