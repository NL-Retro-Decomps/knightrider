// The destructor of the mini map's target visual. The class name is the game's (from its RTTI); the member and
// helper names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

// A counted object of the scene, released without the -1.
class CUnkSceneThing {
public:
    virtual ~CUnkSceneThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkSceneParent {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    // Takes the thing out of its parent; the pointer it returns keeps it until it is dropped.
    virtual CDaviRCPtr<CUnkSceneThing> Unk0xa0(CUnkSceneThing* p_child);
};

class CUnkSceneChild : public CUnkSceneThing {
public:
    char m_unk0x08[0x10];
    CUnkSceneParent* m_parent; // 0x18
};

class CAppCameraPropertyStaticMiniMap {
public:
    class CTargetVisual : public CDaviRC {
    public:
        virtual ~CTargetVisual();

        CDaviRCPtr<CUnkSceneChild> m_object; // 0x08
    };
};

// FUNCTION: KNIGHTRIDER 0x00434830
CAppCameraPropertyStaticMiniMap::CTargetVisual::~CTargetVisual()
{
    if (m_object.Get() && m_object->m_parent) {
        m_object->m_parent->Unk0xa0(m_object.Get());
    }
}

// SYNTHETIC: KNIGHTRIDER 0x00434810
// CAppCameraPropertyStaticMiniMap::CTargetVisual::`scalar deleting destructor'
