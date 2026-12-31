// Constructors of reference counted classes: pairs, scores, tables, menu animation references and others. The
// class names are the game's (from its RTTI); the member names are ours and many types are not known.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkRefProp : public CDaviRC {
public:
    int m_unk0x08; // 0x08
};

// The base of the pairs; its constructor and destructor are in zeroing_constructors.cpp.
class CDaviObjectWithRefProp : public CDaviObjectVirtual {
public:
    CDaviObjectWithRefProp();
    virtual ~CDaviObjectWithRefProp();

    CDaviRCPtr<CUnkRefProp> m_prop; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0060e9a8
class CGameResultPair : public CDaviObjectWithRefProp {
public:
    CGameResultPair(DaviString p_name, int p_value);

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00417800
CGameResultPair::CGameResultPair(DaviString p_name, int p_value) : m_name(p_name), m_value(p_value)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00417880
// CGameResultPair::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060e9b0
class CGameScorePair : public CDaviObjectWithRefProp {
public:
    CGameScorePair(DaviString p_name, int p_value);
    virtual ~CGameScorePair();

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00417840
CGameScorePair::CGameScorePair(DaviString p_name, int p_value) : m_name(p_name), m_value(p_value)
{
}

class CScore : public CDaviRC {
public:
    CScore(const CScore& p_other);
    CScore(const DaviString& p_name, int p_value);
    virtual ~CScore();

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x005316a0
CScore::CScore(const CScore& p_other) : m_name(p_other.m_name), m_value(p_other.m_value)
{
}

// FUNCTION: KNIGHTRIDER 0x005316e0
CScore::CScore(const DaviString& p_name, int p_value) : m_name(p_name), m_value(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x00610028
class CFixedTable : public CDaviRC {
public:
    CFixedTable(const DaviString& p_name);
    // Does not match yet: the rows' release is put in place here.

    DaviString m_name; // 0x08
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x18;
    DaviString m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x0043fb40
CFixedTable::CFixedTable(const DaviString& p_name)
    : m_name(p_name)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043fb80
// CFixedTable::`scalar deleting destructor'

class CUnkVendorItem {
public:
    virtual ~CUnkVendorItem();
};

// What the camera holds counts its references itself; its release does not mark the count.
class CUnkCameraPart {
public:
    virtual ~CUnkCameraPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCameraNode {
public:
    virtual ~CUnkCameraNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x174];
    CDaviRCPtr<CUnkCameraPart> m_unk0x17c;
};

// VTABLE: KNIGHTRIDER 0x00610ec4
class CDaviNiCamera : public CDaviRC {
public:
    CDaviNiCamera();
    virtual ~CDaviNiCamera();

    CDaviRCPtr<CUnkCameraNode> m_unk0x08;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviNiCamera::CDaviNiCamera()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004853d0
// CDaviNiCamera::`scalar deleting destructor'

CDaviNiCamera::~CDaviNiCamera()
{
    CUnkCameraNode* node = m_unk0x08.Get();
    if (node) {
        node->m_unk0x17c = 0;
    }
}

struct CUnkTextPlace {
    CUnkTextPlace() {}
    CUnkTextPlace(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkTextArea {
    CUnkTextArea() {}
    CUnkTextArea(float p_left, float p_right, float p_top, float p_bottom)
        : m_left(p_left), m_right(p_right), m_top(p_top), m_bottom(p_bottom)
    {
    }

    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

struct CUnkTextColour {
    CUnkTextColour() : m_red(1.0f), m_green(1.0f), m_blue(1.0f), m_alpha(1.0f) {}

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

// The size of the screen that the texts are laid out for.
// GLOBAL: KNIGHTRIDER 0x00638328
float g_unk0x00638328 = 640.0f;

// GLOBAL: KNIGHTRIDER 0x0063832c
float g_unk0x0063832c = 480.0f;

// VTABLE: KNIGHTRIDER 0x00610e9c
class CDaviNiFontTextMgr {
public:
    CDaviNiFontTextMgr(int p_unk);
    virtual ~CDaviNiFontTextMgr();

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x04;
    float m_unk0x10;
    CDaviRCPtr<CDaviRC> m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    CUnkTextPlace m_unk0x20;
    CUnkTextArea m_area; // 0x28
    float m_unk0x38;
    CUnkTextColour m_colour; // 0x3c
    int m_unk0x4c;
    int m_unk0x50;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00488970
CDaviNiFontTextMgr::CDaviNiFontTextMgr(int p_unk)
    : m_unk0x10(1.0f), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(CUnkTextPlace(0.0f, 0.0f)),
      m_area(CUnkTextArea(0.0f, g_unk0x00638328, g_unk0x0063832c, 0.0f)), m_unk0x38(0.0f), m_unk0x4c(p_unk),
      m_unk0x50(0)
{
}
#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x00488a00
// CDaviNiFontTextMgr::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00488aa0
CDaviNiFontTextMgr::~CDaviNiFontTextMgr()
{
}

// The game calls it CDaviNiTextWindow (from its RTTI).
// VTABLE: KNIGHTRIDER 0x00610f3c
class CUnkLazyPage : public CDaviRC {
public:
    CUnkLazyPage(int p_unk);
    virtual ~CUnkLazyPage();

    CDaviNiFontTextMgr m_manager; // 0x08
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x5c;
    bool m_unk0x68;
    char m_unk0x6c[0x74 - 0x6c];
    CUnkTextColour m_colour; // 0x74
    int m_unk0x84;
    int m_unk0x88;
    int m_unk0x8c;
    bool m_unk0x90;
    float m_unk0x94;
    int m_unk0x98;
    DaviArray<int> m_unk0x9c;
    CUnkTextPlace m_unk0xa8;
    float m_unk0xb0;
    float m_unk0xb4;
    CDaviRCPtr<CDaviRC> m_unk0xb8;
    int m_unk0xbc;
};

// FUNCTION: KNIGHTRIDER 0x0048bad0
CUnkLazyPage::CUnkLazyPage(int p_unk)
    : m_manager(p_unk), m_unk0x68(true), m_unk0x84(10), m_unk0x88(0),
      m_unk0x8c(0), m_unk0x90(false), m_unk0x94(1.0f), m_unk0xa8(0.0f, 0.0f),
      m_unk0xb0(1.0f), m_unk0xb4(1.0f), m_unk0xb8(0), m_unk0xbc(p_unk)
{
}

class CUnkShadowItem {
public:
    virtual ~CUnkShadowItem();
};

class CUnkShadowTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkShadowTargetProxy : public CDaviRC {
public:
    CUnkShadowTarget* m_object; // 0x08
};

// A pointer to an object that empties when the object goes, as in menu_label_events.cpp.
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            T* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CUnkShadowTargetProxy> m_proxy; // 0x00
};

// VTABLE: KNIGHTRIDER 0x006130d4
class CDaviGameObjectLightingProperty : public CDaviObjectVirtual {
public:
    CDaviGameObjectLightingProperty();
    virtual ~CDaviGameObjectLightingProperty();

    char m_unk0x04[0x14];
    CUnkShadowItem* m_shadow; // 0x18
    char m_unk0x1c[0x40];
    CDaviObjectPtr<CUnkShadowTarget> m_unk0x5c;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectLightingProperty::CDaviGameObjectLightingProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ba0e0
// CDaviGameObjectLightingProperty::`scalar deleting destructor'

CDaviGameObjectLightingProperty::~CDaviGameObjectLightingProperty()
{
    delete m_shadow;
}

// VTABLE: KNIGHTRIDER 0x00610eac
class CDaviNiDeviceVendor : public CDaviRC {
public:
    CDaviNiDeviceVendor(const DaviString& p_name);
    virtual ~CDaviNiDeviceVendor();

    DaviString m_name; // 0x08
    DaviArray<CUnkVendorItem*> m_unk0x0c;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x00486120
CDaviNiDeviceVendor::CDaviNiDeviceVendor(const DaviString& p_name)
    : m_name(p_name), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00486160
// CDaviNiDeviceVendor::`scalar deleting destructor'

CDaviNiDeviceVendor::~CDaviNiDeviceVendor()
{
    for (int i = 0; i < m_unk0x0c.Count(); i++) {
        delete m_unk0x0c[i];
        m_unk0x0c[i] = 0;
    }
    m_unk0x0c.Clear(false);
}

class CDaviGameLevelVizMgr : public CDaviRC {
public:
    CDaviGameLevelVizMgr(const DaviString& p_name, bool p_unk);
    virtual ~CDaviGameLevelVizMgr();

    DaviString m_name; // 0x08
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004b6b70
CDaviGameLevelVizMgr::CDaviGameLevelVizMgr(const DaviString& p_name, bool p_unk)
    : m_name(p_name), m_unk0x0c(p_unk), m_unk0x0d(false), m_unk0x0e(false), m_unk0x10(3)
{
}

struct CUnkAdapterPair {
    int m_first;
    int m_second;
};

// name guessed
class CUnk0x004e72d0 {
public:
    void Unk0x004e72d0(char p_unk);

    char m_unk0x00[0x104];
    bool m_unk0x104;
};

struct CUnkParticleSystem {
    int m_unk0x00[2];
    CUnk0x004e72d0* m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x0061530c
class CVehicleParticleSystemAdapter : public CDaviRC {
public:
    CVehicleParticleSystemAdapter(const DaviString& p_name, const CUnkAdapterPair& p_pair);
    virtual ~CVehicleParticleSystemAdapter();

    DaviString m_name; // 0x08
    bool m_unk0x0c;
    int m_unk0x10;
    CUnkAdapterPair m_unk0x14;
    struct CUnkParticleSystem* m_unk0x1c;
    int m_unk0x20;

    void Unk0x00513b00();
};

// FUNCTION: KNIGHTRIDER 0x005137f0
CVehicleParticleSystemAdapter::CVehicleParticleSystemAdapter(const DaviString& p_name, const CUnkAdapterPair& p_pair)
    : m_name(p_name), m_unk0x0c(false), m_unk0x10(0x11), m_unk0x14(p_pair), m_unk0x1c(0), m_unk0x20(0)
{
}

// VTABLE: KNIGHTRIDER 0x00616a94
class CMenuSoundManager : public CDaviRC {
public:
    CMenuSoundManager();
    virtual ~CMenuSoundManager();

    DaviString m_unk0x08;
    DaviString m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    float m_unk0x18;
    bool m_unk0x1c;
    int m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x0053b5c0
CMenuSoundManager::CMenuSoundManager()
    : m_unk0x10(100.0f), m_unk0x14(0), m_unk0x18(1.0f), m_unk0x1c(false), m_unk0x20(0)
{
}

// The elements' destructor is called, not put in place.
class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object;
};

// What these hold counts its references itself; its release does not mark the count.
class CUnkScenePart {
public:
    virtual ~CUnkScenePart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00610ef0
class CDaviNiScene : public CDaviRC {
public:
    CDaviNiScene();
    virtual ~CDaviNiScene();

    CDaviRCPtr<CUnkScenePart> m_unk0x08;
    int m_unk0x0c;
    bool m_unk0x10;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x14;
    CDaviRCPtr<CUnkScenePart> m_unk0x20;
    bool m_unk0x24;
    bool m_unk0x25;
    float m_unk0x28;
    DaviString m_unk0x2c;
};

// SYNTHETIC: KNIGHTRIDER 0x00489f90
// CDaviNiScene::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0048a040
CDaviNiScene::~CDaviNiScene()
{
}

// FUNCTION: KNIGHTRIDER 0x00489f40
CDaviNiScene::CDaviNiScene()
    : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(false), m_unk0x20(0), m_unk0x24(true), m_unk0x25(true), m_unk0x28(10.0f)
{
}

// The menu animation references. The base's constructor is always put in place.
class CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationRef(bool p_unk0, bool p_unk1, bool p_unk2)
        : m_unk0x04(0), m_unk0x08(0), m_unk0x0c(p_unk0), m_unk0x0d(p_unk1), m_unk0x0e(p_unk2)
    {
    }
    virtual ~CDaviMenuAnimationRef();

    int m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
};

// VTABLE: KNIGHTRIDER 0x00610ff4
class CDaviMenuAnimationNameRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0, bool p_unk1, bool p_unk2);
    virtual ~CDaviMenuAnimationNameRef();

    DaviString m_name; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00491160
CDaviMenuAnimationNameRef::CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0, bool p_unk1, bool p_unk2)
    : CDaviMenuAnimationRef(p_unk0, p_unk1, p_unk2), m_name(p_name)
{
}

// VTABLE: KNIGHTRIDER 0x00611a18
class CDaviMenuAnimationEditGridRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationEditGridRef(void* p_grid, const DaviString& p_name, bool p_unk0, bool p_unk1, bool p_unk2);
    virtual ~CDaviMenuAnimationEditGridRef();

    DaviString m_name; // 0x10
    void* m_grid;      // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00498a40
CDaviMenuAnimationEditGridRef::CDaviMenuAnimationEditGridRef(void* p_grid, const DaviString& p_name, bool p_unk0,
                                                             bool p_unk1, bool p_unk2)
    : CDaviMenuAnimationRef(p_unk0, p_unk1, p_unk2), m_name(p_name), m_grid(p_grid)
{
}

class CDaviMenuObject {
public:
    CDaviMenuObject() : m_unk0x04(0), m_unk0x08(0) {}
    virtual ~CDaviMenuObject();

    int m_unk0x04;
    int m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x006111a8
class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CDaviMenuPropertyBase(const DaviString& p_name);
    virtual ~CDaviMenuPropertyBase();

    DaviString m_name; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004a16d0
CDaviMenuPropertyBase::CDaviMenuPropertyBase(const DaviString& p_name) : m_name(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x00513b00
void CVehicleParticleSystemAdapter::Unk0x00513b00()
{
    CUnk0x004e72d0* system = m_unk0x1c->m_unk0x08;
    if (system->m_unk0x104) {
        system->Unk0x004e72d0(1);
    }
}
// VTABLE: KNIGHTRIDER 0x00615364
class CVehicleUpdateState : public CDaviObjectVirtual {
public:
    CVehicleUpdateState();

    int m_unk0x04;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x08;
    int m_unk0x14[2];
    CDaviRCPtr<CUnkScenePart> m_unk0x1c;
    int m_unk0x20[17];
    CDaviRCPtr<CUnkScenePart> m_unk0x64;
};

// Only here so that the compiler writes the table and the deleting destructor.
CVehicleUpdateState::CVehicleUpdateState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00515430
// CVehicleUpdateState::`scalar deleting destructor'
