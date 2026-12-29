// Constructors and destructors that only set members and the virtual table. The class names are the game's
// (from its RTTI). The member names are ours, a 4 byte value is written as int, and bases are left out where
// the function does not show them.

#pragma auto_inline(off)

// VTABLE: KNIGHTRIDER 0x00610e94
// The release of the elements of CDaviNiFontMgr calls CDaviRC::DeleteThis.
#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviNiFontMgr : public CDaviRC {
public:
    CDaviNiFontMgr();
    virtual ~CDaviNiFontMgr() {}

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
};

// SYNTHETIC: KNIGHTRIDER 0x00486ef0
// CDaviNiFontMgr::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00486ed0
CDaviNiFontMgr::CDaviNiFontMgr()
{
}

// VTABLE: KNIGHTRIDER 0x00610fb4
class CDaviMenuAnimationManager {
public:
    CDaviMenuAnimationManager();
    virtual ~CDaviMenuAnimationManager();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
};

// FUNCTION: KNIGHTRIDER 0x00490a40
CDaviMenuAnimationManager::CDaviMenuAnimationManager() : m_unk0x04(0x0), m_unk0x08(0x0), m_unk0x0c(0x0), m_unk0x10(0x0), m_unk0x14(0x0), m_unk0x18(0x0), m_unk0x1c(0x0), m_unk0x20(0x0), m_unk0x24(0x0), m_unk0x28(0x0), m_unk0x2c(0x0), m_unk0x30(0x0)
{
}

// What the pointers below release. name guessed
class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00612a14
class CChunkColorList : public CDaviObjectVirtual {
public:
    CChunkColorList();

    int m_unk0x04;
    DaviArray<int> m_unk0x08;
};

// SYNTHETIC: KNIGHTRIDER 0x004aa530
// CChunkColorList::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004aca70
CChunkColorList::CChunkColorList() : m_unk0x04(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x00612a70
class CDaviNiTextureCache {
public:
    CDaviNiTextureCache();
    virtual ~CDaviNiTextureCache();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004ada80
CDaviNiTextureCache::CDaviNiTextureCache() : m_unk0x04(0x0), m_unk0x08(0x0), m_unk0x0c(0x0), m_unk0x10(0x0)
{
}

// Released with CDaviRC::DeleteThis put in place, which CDaviRC itself does not do in this file. name guessed
class CUnkDeletedInPlace {
public:
    virtual ~CUnkDeletedInPlace();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00612988
class CShadowSkinTriangles : public CDaviObjectVirtual {
public:
    CShadowSkinTriangles();

    int m_unk0x04;
    DaviArray<int> m_unk0x08;
    CDaviRCPtr<CUnkDeletedInPlace> m_unk0x14;
};

// SYNTHETIC: KNIGHTRIDER 0x004a9750
// CShadowSkinTriangles::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004afb40
CShadowSkinTriangles::CShadowSkinTriangles() : m_unk0x04(0x0)
{
}

class CUnkWaypointEntry {
public:
    virtual ~CUnkWaypointEntry();
};

// VTABLE: KNIGHTRIDER 0x00612af4
class CDaviWaypointSystem : public CDaviObjectVirtual {
public:
    CDaviWaypointSystem();
    virtual ~CDaviWaypointSystem()
    {
        for (int i = 0; i < m_unk0x08.Count(); i++) {
            delete m_unk0x08[i];
        }
    }

    int m_unk0x04;
    DaviArray<CUnkWaypointEntry*> m_unk0x08;
    char m_unk0x14;
    char m_unk0x15[0x3];
    int m_unk0x18;
    char m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x004b1200
CDaviWaypointSystem::CDaviWaypointSystem() : m_unk0x04(0x0), m_unk0x14(0x0), m_unk0x18(0x1), m_unk0x1c(0x0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b1230
// CDaviWaypointSystem::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061331c
class CDaviMemoryCard : public CDaviRC {
public:
    CDaviMemoryCard();

    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004bfa30
CDaviMemoryCard::CDaviMemoryCard() : m_unk0x08(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x00614024
class CTimeOfDaySettings : public CDaviObjectVirtual {
public:
    CTimeOfDaySettings();

    int m_unk0x04;
    DaviArray<DaviString> m_unk0x08;
    DaviArray<DaviString> m_unk0x14;
    char m_unk0x20;
};

// SYNTHETIC: KNIGHTRIDER 0x004e8b10
// CTimeOfDaySettings::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004e8ae0
CTimeOfDaySettings::CTimeOfDaySettings() : m_unk0x04(0x0), m_unk0x20(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x006145fc
class CEffectParticleSkinSettings : public CDaviRC {
public:
    CEffectParticleSkinSettings();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
};

// FUNCTION: KNIGHTRIDER 0x004f2a60
CEffectParticleSkinSettings::CEffectParticleSkinSettings() : m_unk0x08(0x0), m_unk0x0c(0x0), m_unk0x10(0x0), m_unk0x14(0x0), m_unk0x18(0xbf800000), m_unk0x1c(0x3f800000), m_unk0x20(0x0), m_unk0x24(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x00614858
class CEffectTextureJitter : public CDaviObjectVirtual {
public:
    CEffectTextureJitter();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    DaviArray<int> m_unk0x14;
};

// SYNTHETIC: KNIGHTRIDER 0x004f98a0
// CEffectTextureJitter::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004f9870
CEffectTextureJitter::CEffectTextureJitter() : m_unk0x04(0x0), m_unk0x08(0x0), m_unk0x0c(0x3dcccccd), m_unk0x10(0x3e4ccccd)
{
}

// VTABLE: KNIGHTRIDER 0x00614bf4
class CBrakingStrategy {
public:
    CBrakingStrategy(int p_unk0);
    virtual ~CBrakingStrategy();

    int m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004ff7d0
CBrakingStrategy::CBrakingStrategy(int p_unk0) : m_unk0x04(0x0), m_unk0x08(p_unk0)
{
}

// VTABLE: KNIGHTRIDER 0x00614da0
class CDefaultBrakingStrategy : public CBrakingStrategy {
public:
    CDefaultBrakingStrategy(int p_unk0);

    bool m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x005028b0
CDefaultBrakingStrategy::CDefaultBrakingStrategy(int p_unk0) : CBrakingStrategy(p_unk0), m_unk0x0c(false)
{
}

// VTABLE: KNIGHTRIDER 0x00614ac4
class CABSBrakingStrategy : public CBrakingStrategy {
public:
    CABSBrakingStrategy(int p_unk0);

    bool m_unk0x0c;
    bool m_unk0x0d;
};

// FUNCTION: KNIGHTRIDER 0x004fb7a0
CABSBrakingStrategy::CABSBrakingStrategy(int p_unk0) : CBrakingStrategy(p_unk0), m_unk0x0c(false), m_unk0x0d(false)
{
}

// VTABLE: KNIGHTRIDER 0x00614ddc
class CGlowableObject : public CDaviObjectVirtual {
public:
    CGlowableObject();

    int m_unk0x04;
    char m_unk0x08;
    char m_unk0x09[0x3];
    CDaviRCPtr<CUnkCounted> m_unk0x0c;
    char m_unk0x10;
    char m_unk0x11[0x3];
    CDaviRCPtr<CUnkCounted> m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
};

// SYNTHETIC: KNIGHTRIDER 0x00502ce0
// CGlowableObject::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00502cb0
CGlowableObject::CGlowableObject() : m_unk0x04(0x0), m_unk0x08(0x0), m_unk0x10(0x0), m_unk0x18(0x0), m_unk0x1c(0x11)
{
}

// VTABLE: KNIGHTRIDER 0x00616640
class CGameDataVisitor {
public:
    CGameDataVisitor();
    virtual ~CGameDataVisitor();

    char m_unk0x04;
};

// FUNCTION: KNIGHTRIDER 0x0052f3c0
CGameDataVisitor::CGameDataVisitor() : m_unk0x04(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x00616688
class CSizeOfVisitor : public CGameDataVisitor {
public:
    CSizeOfVisitor(void* p_sizer);

    void* m_sizer; // 0x08
    int m_size;    // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0052f410
CSizeOfVisitor::CSizeOfVisitor(void* p_sizer) : m_sizer(p_sizer), m_size(0)
{
}

// VTABLE: KNIGHTRIDER 0x00616724
class CMissionResults : public CDaviRC {
public:
    CMissionResults();

    int m_unk0x08;
    char m_unk0x0c[0x4];
    char m_unk0x10;
    char m_unk0x11;
    char m_unk0x12;
};

// FUNCTION: KNIGHTRIDER 0x00532120
CMissionResults::CMissionResults() : m_unk0x08(0x0), m_unk0x10(0x0), m_unk0x11(0x0), m_unk0x12(0x0)
{
}

// VTABLE: KNIGHTRIDER 0x00614dd0
class CGearboxStrategy {
public:
    CGearboxStrategy(void* p_unk);
    virtual ~CGearboxStrategy();

    int m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x00502ad0
CGearboxStrategy::CGearboxStrategy(void* p_unk) : m_unk0x04(0x0), m_unk0x08(reinterpret_cast<int>(p_unk))
{
}
