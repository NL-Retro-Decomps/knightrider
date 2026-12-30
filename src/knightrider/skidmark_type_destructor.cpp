// The deleting destructor of an object type with three shared objects and a row of numbers. It is likely that of
// the skid marks; the names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainShared {
public:
    virtual ~CUnkPlainShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObjectType {
public:
    CDaviGameObjectType();
    virtual ~CDaviGameObjectType(); // game_object_type_destructor.cpp

    char m_unk0x04[0x30];
};

class CUnkMarkingType : public CDaviGameObjectType {
public:
    CUnkMarkingType();

    CDaviRCPtr<CDaviRC> m_first;          // 0x34
    int m_unk0x38;                        // 0x38
    CDaviRCPtr<CUnkPlainShared> m_second; // 0x3c
    CDaviRCPtr<CUnkPlainShared> m_third;  // 0x40
    DaviArray<int> m_numbers;             // 0x44
};

// SYNTHETIC: KNIGHTRIDER 0x004ffdc0
// CUnkMarkingType::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkMarkingType::CUnkMarkingType()
{
}
