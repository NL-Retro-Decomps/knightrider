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

// Four words, which small_vectors.cpp moves. The name is ours.
struct CUnkQuad {
    int m_unk0x00[4];
};

CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to); // small_vectors.cpp

// A row of them, which moves its items through a function. It destroys itself as a DaviArray does.
struct CUnkQuadRow {
    CUnkQuadRow() : m_items(0), m_count(0), m_capacity(0) {}

    ~CUnkQuadRow()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void Add(const CUnkQuad& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = m_count + 1 - m_count;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x7ffffff) {
                capacity = 0x7ffffff;
            }
            CUnkQuad* items = (CUnkQuad*) operator new(capacity * sizeof(CUnkQuad));
            Unk0x004fb660(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkQuad(p_item);
        m_count++;
    }

    CUnkQuad* m_items; // 0x00
    int m_count;       // 0x04
    int m_capacity;    // 0x08
};

// What the morpher data is read from, as far as the constructor shows it. The names are ours.
struct CUnkColorKeys {
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    virtual ~CUnkColorKeys();

    int m_refs;                  // 0x04
    unsigned short m_keyCount;   // 0x08
    char m_unk0x0a[0x24 - 0x0a];
    CUnkQuad* m_keys;            // 0x24
};

class DaviNiSceneColorMorpherData {
public:
    // VTABLE: KNIGHTRIDER 0x00612a1c
    class CGeomElement : public CDaviRC {
    public:
        CGeomElement(CDaviRCPtr<CUnkColorKeys> p_keys);

        CDaviRCPtr<CUnkColorKeys> m_keys; // 0x08
        CUnkQuadRow m_colors;             // 0x0c
    };
};

// FUNCTION: KNIGHTRIDER 0x004ac680
DaviNiSceneColorMorpherData::CGeomElement::CGeomElement(CDaviRCPtr<CUnkColorKeys> p_keys) : m_keys(p_keys)
{
    if (m_keys->m_keys) {
        for (int i = 0; i < m_keys->m_keyCount; i++) {
            CUnkQuad* keys = m_keys->m_keys;
            m_colors.Add(keys[i]);
        }
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004ac7b0
// DaviNiSceneColorMorpherData::CGeomElement::`scalar deleting destructor'

struct CRefCounted;

// A counted pointer.
class CLeaf0x00490050 {
public:
    CLeaf0x00490050(CRefCounted* p_unk); // leaf_getters_100c.cpp

    CRefCounted* m_object;
};

// VTABLE: KNIGHTRIDER 0x00612c3c
class CShadowSkin : public CDaviRC {
public:
    CShadowSkin();

    bool Unk0x004b26a0(CRefCounted* p_node);

    DaviArray<int> m_unk0x08;
    CDaviRCPtr<CUnkCounted> m_unk0x14;
};

CShadowSkin::CShadowSkin()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b2810
// CShadowSkin::`scalar deleting destructor'

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b26a0
bool CShadowSkin::Unk0x004b26a0(CRefCounted* p_node)
{
    return false;
}

// STUB: KNIGHTRIDER 0x004b3000
void Unk0x004b3000(CLeaf0x00490050 p_node, CShadowSkin* p_skin, int p_unk0, int p_unk1)
{
}
#pragma auto_inline(on)

// Makes the shadow of a node. LIKELY the second call looks further when the node itself gives nothing.
// FUNCTION: KNIGHTRIDER 0x004b27b0
CShadowSkin* Unk0x004b27b0(CRefCounted* p_node, int p_unk)
{
    CShadowSkin* skin = new CShadowSkin;
    if (!skin->Unk0x004b26a0(p_node)) {
        Unk0x004b3000(p_node, skin, p_unk, 0);
    }
    return skin;
}
