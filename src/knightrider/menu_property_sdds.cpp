// The deleting destructors of the menu properties. The templates are the game's CDaviMenuProperty (from its RTTI),
// one function for several of them; the names below are ours.

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release(); // davi_rc.h

    int m_refs; // 0x04
};

// Declared without bodies, so that the rows call the destructor (ini_file_system.cpp has it).
template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr();

    T* m_object;
};

class CFixedProperty;

// A shared object that is released in place of a row's call.
struct CUnkReleasedRef {
    ~CUnkReleasedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CUnkPropertyBase : public CDaviObjectVirtual {
public:
    CUnkPropertyBase();

    int m_unk0x04;
    int m_unk0x08;
    DaviString m_name;                                   // 0x0c
    int m_unk0x10;                                       // 0x10
    DaviArray<CUnkReleasedRef> m_listeners;            // 0x14
    DaviArray<CDaviRCPtr<CFixedProperty> > m_values;     // 0x20
};

// SYNTHETIC: KNIGHTRIDER 0x004a8670
// CUnkPropertyBase::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkPropertyBase::CUnkPropertyBase()
{
}

// A shared object that is released in place, with its count set to -1 first.
struct CUnkPlainRef {
    ~CUnkPlainRef()
    {
        CDaviRC* object = m_object;
        if (object && --object->m_refs == 0) {
            object->m_refs = -1;
            delete object;
        }
    }

    CDaviRC* m_object;
};

class CUnkFontProperty : public CUnkPropertyBase {
public:
    CUnkFontProperty();

    CUnkPlainRef m_fonts[3];        // 0x2c
};

// Does not match yet: a row calls the deleting destructor of its items.
// SYNTHETIC: KNIGHTRIDER 0x004a8710
// CUnkFontProperty::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkFontProperty::CUnkFontProperty()
{
}
