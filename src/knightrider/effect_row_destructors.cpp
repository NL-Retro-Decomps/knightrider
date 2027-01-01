// Deleting destructors of game objects with shared members: LIKELY the animation controller, and the sky box.
// CDaviGameObject and CDaviGameObjectSkyBox are the game's names (from its RTTI), the others are ours.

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

// The CDaviNiCamera of sky_box_making.cpp.
class CUnkSkyCamera : public CDaviRC {
public:
    CUnkSkyNode* m_node; // 0x08
};

// VTABLE: KNIGHTRIDER 0x00613178
class CDaviGameObjectSkyBox : public CDaviGameObject {
public:
    CDaviGameObjectSkyBox();
    virtual ~CDaviGameObjectSkyBox()
    {
        CUnkSkyCamera* camera = m_camera.Get();
        if (camera && camera->m_node) {
            camera->m_node->m_shape = 0;
        }
        m_scene = 0;
    }

    CDaviRCPtr<CDaviRC> m_scene;        // 0xc4: a CDaviNiScene
    CDaviRCPtr<CUnkSkyCamera> m_camera; // 0xc8
};

// SYNTHETIC: KNIGHTRIDER 0x004bd6a0
// CDaviGameObjectSkyBox::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectSkyBox::CDaviGameObjectSkyBox()
{
}
