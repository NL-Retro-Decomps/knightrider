// Deleting destructors of classes whose members release themselves. The class names are the game's (from its
// RTTI); the member names are ours and many types are not known. The constructors have no address: they are
// only here so that the compiler writes the virtual tables.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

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

class Daemon {
public:
    class CSymbol : public CDaviRC {
    public:
        CSymbol();

        DaviString m_unk0x08;
        CDaviRCPtr<CDaviRC> m_unk0x0c;
    };
};

Daemon::CSymbol::CSymbol()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005558b0
// Daemon::CSymbol::`scalar deleting destructor'

class CAppCameraPropertyStaticTargetInspect {
public:
    class CTargetVisual : public CDaviRC {
    public:
        CTargetVisual();

        DaviString m_unk0x08;
        DaviString m_unk0x0c;
        CDaviRCPtr<CUnkCounted> m_unk0x10;
    };
};

CAppCameraPropertyStaticTargetInspect::CTargetVisual::CTargetVisual()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00407410
// CAppCameraPropertyStaticTargetInspect::CTargetVisual::`scalar deleting destructor'

class CGeneralVehicleType {
public:
    class CCreateArgs : public CDaviRC {
    public:
        CCreateArgs();

        int m_unk0x08;
        DaviString m_unk0x0c;
        char m_unk0x10[8];
        CDaviRCPtr<CUnkCounted> m_unk0x18;
        char m_unk0x1c[0x48];
        DaviString m_unk0x64;
    };
};

CGeneralVehicleType::CCreateArgs::CCreateArgs()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00410230
// CGeneralVehicleType::CCreateArgs::`scalar deleting destructor'

class CEffectColorJitter : public CDaviObjectVirtual {
public:
    CEffectColorJitter();

    char m_unk0x04[0x10];
    DaviArray<int> m_unk0x14;
    DaviArray<int> m_unk0x20;
};

CEffectColorJitter::CEffectColorJitter()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ee6e0
// CEffectColorJitter::`scalar deleting destructor'

class DaviNiSceneColorMorpherData {
public:
    class CGeomElement : public CDaviRC {
    public:
        CGeomElement();

        CDaviRCPtr<CUnkCounted> m_unk0x08;
        DaviArray<int> m_unk0x0c;
    };
};

DaviNiSceneColorMorpherData::CGeomElement::CGeomElement()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ac7b0
// DaviNiSceneColorMorpherData::CGeomElement::`scalar deleting destructor'

class CShadowSkin : public CDaviRC {
public:
    CShadowSkin();

    DaviArray<int> m_unk0x08;
    CDaviRCPtr<CUnkCounted> m_unk0x14;
};

CShadowSkin::CShadowSkin()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b2810
// CShadowSkin::`scalar deleting destructor'
