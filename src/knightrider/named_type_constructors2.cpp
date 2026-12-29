// More constructors of types that pass their name to the base. The class names are the game's (from its RTTI); the order of the classes is ours.

#include "camera_property_static_base.h"
#include "object_types.h"
#include "shared_bases.h"
#include "form_bases.h"

// Declared only as far as needed here: its constructor is not matched yet.
class CDGOOverlayElementType : public CDaviMenuNodeType {
public:
    CDGOOverlayElementType(const DaviString& p_name);
    virtual ~CDGOOverlayElementType();
};

// Declared only as far as needed here: its constructor is not matched yet.

// Declared only as far as needed here: its constructor is not matched yet.
class CRaceMenuWindowType {
public:
    CRaceMenuWindowType(const DaviString& p_name);
    virtual ~CRaceMenuWindowType();
};

// VTABLE: KNIGHTRIDER 0x0060ee24
class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();

public:
    virtual ~CDaviCameraPropertyDynamic();
};

// FUNCTION: KNIGHTRIDER 0x0041e460
CDaviCameraPropertyDynamic::CDaviCameraPropertyDynamic() : CDaviCameraProperty("")
{
}

// name guessed: the class at [g_unk0x006591e4 + 0x08], the target of Unk0x004bd920.
// An object of the scene, as far as used here: the bit hides it.
struct CUnkSkyNode {
    char m_unk0x00[0x14];
    unsigned short m_hidden : 1; // 0x14
    char m_unk0x16[2];
    CUnkSkyNode* m_next; // 0x18
};

struct CUnkSkyState {
    char m_unk0x00[0xc4];
    CUnkSkyNode* m_first; // 0xc4
    char m_unk0xc8[0x1c];
    CUnkSkyNode** m_nodes; // 0xe4
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

class CUnk0x0056f730 { // name guessed
public:
    void Unk0x0056f730();
};

struct CUnkSkyPart {
    char m_unk0x00[8];
    CUnkSkyState* m_state; // 0x08
};

struct CUnkSkyCamera {
    char m_unk0x00[0x44];
    CUnkSkyPart* m_unk0x44;
};

class CDaviGameObjectSkyBox {
public:
    void Unk0x004bd920(int p_unk, int p_unk2); // name guessed

    char m_unk0x00[0x6c];
    CUnkSkyCamera* m_unk0x6c; // 0x6c
    char m_unk0x70[0x54];
    CUnkSkyPart* m_unk0xc4; // 0xc4
    CUnkSkyPart* m_unk0xc8; // 0xc8
};

// name guessed: the object pointed to by the global at 0x006591e4.
struct CUnk0x006591e4 {
    char m_unk0x00[0x8];
    CDaviGameObjectSkyBox* m_unk0x08;
};

// Declared as CUnkOne in zeroed_globals.cpp; the mangled name includes the type,
// so the declaration here must use the same type and reinterpret it as a pointer.
struct CUnkOne;
extern CUnkOne g_unk0x006591e4;

// VTABLE: KNIGHTRIDER 0x0060ef10
class CDaviCameraPropertyStaticSkyBox : public CDaviCameraPropertyStatic {
public:
    CDaviCameraPropertyStaticSkyBox();
    void Unk0x0041fb80(int p_unk, int p_unk2); // name guessed

public:
    virtual ~CDaviCameraPropertyStaticSkyBox();
};

// FUNCTION: KNIGHTRIDER 0x0041f9f0
CDaviCameraPropertyStaticSkyBox::CDaviCameraPropertyStaticSkyBox() : CDaviCameraPropertyStatic("")
{
}

// FUNCTION: KNIGHTRIDER 0x0041fb80
void CDaviCameraPropertyStaticSkyBox::Unk0x0041fb80(int p_unk, int p_unk2)
{
    if (!p_unk2) {
        (*reinterpret_cast<CUnk0x006591e4**>(&g_unk0x006591e4))->m_unk0x08->Unk0x004bd920(p_unk, 0);
    }
}

// Keeps the STUB out of line, so Unk0x0041fb80 above calls it instead of inlining it.
#pragma auto_inline(off)
// Hides the box, shows what the camera looks at, has that updated and shows the box again.
// FUNCTION: KNIGHTRIDER 0x004bd920
void CDaviGameObjectSkyBox::Unk0x004bd920(int p_unk, int p_unk2)
{
    if (!p_unk2 && m_unk0xc8) {
        CUnkSkyState* state = m_unk0xc4->m_state;
        unsigned int i;
        for (i = 0; i < state->m_count; i++) {
            CUnkSkyNode* node = state->m_nodes[i];
            if (node) {
                node->m_hidden = 1;
            }
        }
        for (CUnkSkyNode* shown = m_unk0x6c->m_unk0x44->m_state->m_first; shown; shown = shown->m_next) {
            shown->m_hidden = 0;
        }
        reinterpret_cast<CUnk0x0056f730*>(m_unk0xc8->m_state)->Unk0x0056f730();
        state = m_unk0xc4->m_state;
        for (i = 0; i < state->m_count; i++) {
            CUnkSkyNode* node = state->m_nodes[i];
            if (node) {
                node->m_hidden = 0;
            }
        }
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004e9a20
CEffectAnimationControllerType::CEffectAnimationControllerType() : CDaviGameObjectType("EffectAnimationController")
{
}

// FUNCTION: KNIGHTRIDER 0x004eb960
CEffectAnimatedSoundType::CEffectAnimatedSoundType() : CDaviGameObjectType("EffectAnimatedSound")
{
}

// FUNCTION: KNIGHTRIDER 0x004ebd60
CEffectBoltType::CEffectBoltType() : CDaviGameObjectType("EffectBolt")
{
}

// FUNCTION: KNIGHTRIDER 0x004eee50
CEffectDeformerBendType::CEffectDeformerBendType() : CDaviGameObjectType("EffectDeformerBend")
{
}

// FUNCTION: KNIGHTRIDER 0x004ef990
CEffectDummyType::CEffectDummyType() : CDaviGameObjectType("EffectDummy")
{
}

// FUNCTION: KNIGHTRIDER 0x004f8b70
CEffectPhysicsType::CEffectPhysicsType() : CDaviGameObjectWithPhysicsType("EffectPhysics")
{
}

class CEnvironmentalSoundTrigger;

// VTABLE: KNIGHTRIDER 0x00616404
class CEnvironmentalSoundTriggerType : public CDaviGameObjectPhantomType {
public:
    CEnvironmentalSoundTriggerType();
    CEnvironmentalSoundTrigger* Unk0x0052e3b0(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0052e370
CEnvironmentalSoundTriggerType::CEnvironmentalSoundTriggerType() : CDaviGameObjectPhantomType("EnvironmentalSoundTrigger")
{
}

// name guessed
// The constructor of CEnvironmentalSoundTrigger (0x0052e580) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. data/classes.tsv lists CDaviGameObjectPhantom as the first
// base; its constructor (0x004bb070) is not matched yet either, so the base part stays padding.
#pragma auto_inline(off)
#include "environmental_sound_trigger.h"

// FUNCTION: KNIGHTRIDER 0x0052e3b0
CEnvironmentalSoundTrigger* CEnvironmentalSoundTriggerType::Unk0x0052e3b0(void* p_unk)
{
    return new CEnvironmentalSoundTrigger(p_unk, this);
}

// STUB: KNIGHTRIDER 0x0052e580
CEnvironmentalSoundTrigger::CEnvironmentalSoundTrigger(void* p_unk, CEnvironmentalSoundTriggerType* p_type)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x006164cc
class CDaviGameObjectCollisionFilterType : public CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectCollisionFilterType();

public:
    virtual ~CDaviGameObjectCollisionFilterType();
};

// FUNCTION: KNIGHTRIDER 0x0052e670
CDaviGameObjectCollisionFilterType::CDaviGameObjectCollisionFilterType() : CDaviGameObjectWithPhysicsType("CollisionFilter")
{
}

class CFormNavigation;

// VTABLE: KNIGHTRIDER 0x0061713c
class CFormNavigationType : public CRaceMenuWindowType {
public:
    CFormNavigationType();
    CFormNavigation* Unk0x0053efc0(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x0053ef80
CFormNavigationType::CFormNavigationType() : CRaceMenuWindowType("MenuNavigation")
{
}

// The constructor of CFormNavigation (0x0053f050) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. The size is what the program passes to operator new.
#pragma auto_inline(off)
// name guessed
// VTABLE: KNIGHTRIDER 0x00617178
class CFormNavigation : public CRaceMenuWindow {
public:
    CFormNavigation(void* p_unk, CFormNavigationType* p_type);

private:
    char m_unk0x288[0x8];
    CDaviMenuControlField m_unk0x290;
    CDaviMenuControlField m_unk0x2a4;
    CDaviMenuControlField m_unk0x2b8;
    CDaviMenuControlField m_unk0x2cc;
};

// FUNCTION: KNIGHTRIDER 0x0053f050
CFormNavigation::CFormNavigation(void* p_unk, CFormNavigationType* p_type)
    : CRaceMenuWindow(p_unk, p_type)
{
    m_unk0x290.m_unk0x10 = "LblInfo";
    Unk0x004a5bf0(&m_unk0x290);
    m_unk0x2a4.m_unk0x10 = "LblSquare";
    Unk0x004a5bf0(&m_unk0x2a4);
    m_unk0x2b8.m_unk0x10 = "LblTriangle";
    Unk0x004a5bf0(&m_unk0x2b8);
    m_unk0x2cc.m_unk0x10 = "LblCross";
    Unk0x004a5bf0(&m_unk0x2cc);
}

// FUNCTION: KNIGHTRIDER 0x0053efc0
CFormNavigation* CFormNavigationType::Unk0x0053efc0(void* p_unk)
{
    return new CFormNavigation(p_unk, this);
}

#pragma auto_inline(on)

class CAppMCMessageWindow;

// VTABLE: KNIGHTRIDER 0x0061810c
class CAppMCMessageWindowType : public CDaviMenuWindowType {
public:
    CAppMCMessageWindowType();
    CAppMCMessageWindow* Unk0x00549880(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00549840
CAppMCMessageWindowType::CAppMCMessageWindowType() : CDaviMenuWindowType("M_MemoryMenu")
{
}

// The constructor of CAppMCMessageWindow (0x005498b0) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. The size is what the program passes to operator new.
#pragma auto_inline(off)
// name guessed
// VTABLE: KNIGHTRIDER 0x00618148
class CAppMCMessageWindow : public CDaviMenuWindow {
public:
    CAppMCMessageWindow(void* p_unk, CAppMCMessageWindowType* p_type);

private:
    char m_unk0x004[0x280];
    CDaviMenuControlField m_unk0x284;
    CDaviMenuControlField m_unk0x298;
    int m_unk0x2ac;
};

// FUNCTION: KNIGHTRIDER 0x005498b0
CAppMCMessageWindow::CAppMCMessageWindow(void* p_unk, CAppMCMessageWindowType* p_type)
    : CDaviMenuWindow(p_unk, p_type)
{
    m_unk0x284.m_unk0x10 = "LblMemoryMenu";
    Unk0x004a5bf0(&m_unk0x284);
    m_unk0x298.m_unk0x10 = "LblMemoryComments";
    Unk0x004a5bf0(&m_unk0x298);
    m_unk0x2ac = 0;
}

// FUNCTION: KNIGHTRIDER 0x00549880
CAppMCMessageWindow* CAppMCMessageWindowType::Unk0x00549880(void* p_unk)
{
    return new CAppMCMessageWindow(p_unk, this);
}

#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x006187f0
class CDGOOverlayElementAnimableType : public CDGOOverlayElementType {
public:
    CDGOOverlayElementAnimableType();
    CDGOOverlayElementAnimableType(const DaviString& p_name);
};

// FUNCTION: KNIGHTRIDER 0x00552900
CDGOOverlayElementAnimableType::CDGOOverlayElementAnimableType() : CDGOOverlayElementType("OverlayElementAnimable")
{
}

class CDGOOverlayElementAnimableText;

// VTABLE: KNIGHTRIDER 0x00618764
class CDGOOverlayElementAnimableTextType : public CDGOOverlayElementAnimableType {
public:
    CDGOOverlayElementAnimableTextType();
    CDGOOverlayElementAnimableText* Unk0x00552680(void* p_unk); // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00552640
CDGOOverlayElementAnimableTextType::CDGOOverlayElementAnimableTextType() : CDGOOverlayElementAnimableType("OverlayElementAnimableText")
{
}

// The constructor of CDGOOverlayElementAnimableText (0x00552760) is not matched yet, so it stays a stub
// and the new in the factory below pairs with it. auto_inline is off for the stub so the new
// keeps the constructor out of line. The size is what the program passes to operator new.
#pragma auto_inline(off)
// name guessed
class CDGOOverlayElementAnimableText {
public:
    CDGOOverlayElementAnimableText(void* p_unk, CDGOOverlayElementAnimableTextType* p_type);

private:
    char m_unk0x00[0x194];
};

// FUNCTION: KNIGHTRIDER 0x00552680
CDGOOverlayElementAnimableText* CDGOOverlayElementAnimableTextType::Unk0x00552680(void* p_unk)
{
    return new CDGOOverlayElementAnimableText(p_unk, this);
}

// STUB: KNIGHTRIDER 0x00552760
CDGOOverlayElementAnimableText::CDGOOverlayElementAnimableText(void* p_unk, CDGOOverlayElementAnimableTextType* p_type)
{
}
#pragma auto_inline(on)

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0041e4c0
CDaviCameraPropertyDynamic::~CDaviCameraPropertyDynamic()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041e4a0
// CDaviCameraPropertyDynamic::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0041fa50
CDaviCameraPropertyStaticSkyBox::~CDaviCameraPropertyStaticSkyBox()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041fa30
// CDaviCameraPropertyStaticSkyBox::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0052e6d0
CDaviGameObjectCollisionFilterType::~CDaviGameObjectCollisionFilterType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052e6b0
// CDaviGameObjectCollisionFilterType::`scalar deleting destructor'

#pragma auto_inline(on)
