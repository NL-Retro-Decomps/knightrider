// Deleting destructors of game objects with shared members. They are likely those of the animation controller and
// the sky box; the names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkSharedPart {
public:
    virtual ~CUnkSharedPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject(); // game_object_forward.cpp

    char m_unk0x04[0xc0];
};

class CUnkPartedEffect : public CDaviGameObject {
public:
    CUnkPartedEffect();

    int m_unk0xc4;                                   // 0xc4
    DaviString m_name;                               // 0xc8
    int m_unk0xcc;                                   // 0xcc
    CDaviRCPtr<CDaviRC> m_owner;                     // 0xd0
    DaviArray<CDaviRCPtr<CUnkSharedPart> > m_parts;  // 0xd4
};

// SYNTHETIC: KNIGHTRIDER 0x004e9c20
// CUnkPartedEffect::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkPartedEffect::CUnkPartedEffect()
{
}

struct CUnkSkyNode {
    char m_unk0x00[0x17c];
    CDaviRCPtr<CUnkSharedPart> m_shape; // 0x17c
};

class CUnkSkyHolder : public CDaviRC {
public:
    CUnkSkyNode* m_node; // 0x08
};

// VTABLE: KNIGHTRIDER 0x00613178
class CUnkSkyObject : public CDaviGameObject {
public:
    CUnkSkyObject();
    virtual ~CUnkSkyObject()
    {
        CUnkSkyHolder* sky = m_sky.Get();
        if (sky && sky->m_node) {
            sky->m_node->m_shape = 0;
        }
        m_camera = 0;
    }

    CDaviRCPtr<CDaviRC> m_camera;    // 0xc4
    CDaviRCPtr<CUnkSkyHolder> m_sky; // 0xc8
};

// SYNTHETIC: KNIGHTRIDER 0x004bd6a0
// CUnkSkyObject::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkSkyObject::CUnkSkyObject()
{
}
