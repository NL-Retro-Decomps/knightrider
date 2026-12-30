// Constructors of types that give their base a name. The class names are the game's (from its RTTI), except
// the CUnk ones; the member names are ours and a 4 byte value is written as int.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "object_types.h"

// three members that are set to zero together
struct CUnkZeros {
    CUnkZeros() : a(0), b(0), c(0) {}
    int a, b, c;
};

// VTABLE: KNIGHTRIDER 0x006162a8
class CGOLanternType : public CDaviGameObjectType {
public:
    CGOLanternType();

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x34;
};

// SYNTHETIC: KNIGHTRIDER 0x0052cc80
// CGOLanternType::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0052cc40
CGOLanternType::CGOLanternType() : CDaviGameObjectType("Lantern")
{
}

// An object that counts its own references and goes without the -1.
class CUnkStartObject {
public:
    virtual ~CUnkStartObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkStartPosition {
    int m_unk0x00;
    DaviString m_name;                        // 0x04
    CDaviRCPtr<CUnkStartObject> m_object; // 0x08
    int m_unk0x0c[3];
};

// SYNTHETIC: KNIGHTRIDER 0x005016c0
// CDaviGameObjectStartPositionType::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00614d54
class CDaviGameObjectStartPositionType : public CDaviGameObjectType {
public:
    CDaviGameObjectStartPositionType();

    DaviArray<CUnkStartPosition> m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00501680
CDaviGameObjectStartPositionType::CDaviGameObjectStartPositionType() : CDaviGameObjectType("PlayerStart")
{
}
