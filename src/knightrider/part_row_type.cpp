// The deleting destructor of an object type that holds a row of parts. The names are ours.

#include "davi_array.h"

#pragma auto_inline(off)

class CDaviGameObjectType {
public:
    CDaviGameObjectType();
    virtual ~CDaviGameObjectType(); // game_object_type_destructor.cpp

    char m_unk0x04[0x30];
};

class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // target_settings.cpp

    void* m_part;
};

class CUnkPartRowType : public CDaviGameObjectType {
public:
    CUnkPartRowType();

    DaviArray<CUnkHullPartPtr> m_parts; // 0x34
};

// SYNTHETIC: KNIGHTRIDER 0x004f8bb0
// CUnkPartRowType::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkPartRowType::CUnkPartRowType()
{
}
