// The deleting destructor of a streamed shadow skin, as it is likely; the names are ours.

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

class CUnkSkinBase {
public:
    virtual ~CUnkSkinBase();

    char m_unk0x04[0xdc];
};

class CUnkSkinStream : public CUnkSkinBase {
public:
    CUnkSkinStream();

    DaviArray<int> m_numbers;                         // 0xe0
    DaviArray<CUnkReleasedRef> m_objects;             // 0xec
    DaviArray<CDaviRCPtr<CFixedProperty> > m_values;  // 0xf8
};

// SYNTHETIC: KNIGHTRIDER 0x004a92c0
// CUnkSkinStream::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkSkinStream::CUnkSkinStream()
{
}
