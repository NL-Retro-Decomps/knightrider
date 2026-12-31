// Deleting destructors of classes that are inside another class, or whose destructor the compiler writes
// itself. The class names are the game's (from its RTTI). Whether an outer name is a class or a namespace is
// not known. A destructor marked STUB is not matched yet. The constructors without an address are only here so
// that the compiler writes the virtual table.

#include "camera_property_static_base.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0041e440
CDaviCameraProperty::~CDaviCameraProperty()
{
}

// FUNCTION: KNIGHTRIDER 0x0041f940
CDaviCameraPropertyStatic::~CDaviCameraPropertyStatic()
{
}

// VTABLE: KNIGHTRIDER 0x0060e848
class CAppCameraPropertyStaticDummy : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticDummy();
};

CAppCameraPropertyStaticDummy::CAppCameraPropertyStaticDummy()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004127e0
// CAppCameraPropertyStaticDummy::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004e2010
// CDaviCodec::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613c3c
class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

// FUNCTION: KNIGHTRIDER 0x004e2000
CDaviCodec::CDaviCodec()
{
}

// FUNCTION: KNIGHTRIDER 0x004e2030
CDaviCodec::~CDaviCodec()
{
}

// VTABLE: KNIGHTRIDER 0x00613c2c
class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec();
    virtual ~CDaviLzssCodec();
    int Unk0x004e1d40(char* p_to, const char* p_from, int p_size);

    int m_unk0x04;
    bool m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004e18c0
CDaviLzssCodec::CDaviLzssCodec() : m_unk0x04(0x400), m_unk0x08(false)
{
}

// STUB: KNIGHTRIDER 0x004e1d40
int CDaviLzssCodec::Unk0x004e1d40(char* p_to, const char* p_from, int p_size)
{
    return 0;
}

// The deleting destructor has it put in place.
#pragma auto_inline(on)
// FUNCTION: KNIGHTRIDER 0x004e1910
CDaviLzssCodec::~CDaviLzssCodec()
{
}
#pragma auto_inline(off)

// SYNTHETIC: KNIGHTRIDER 0x004e18e0
// CDaviLzssCodec::`scalar deleting destructor'

// What the batch holds counts its references itself; its release does not mark the count.
class CUnkBatchData {
public:
    virtual ~CUnkBatchData();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00612990
class CBatchGeom : public CDaviRC {
public:
    CBatchGeom();

    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    int m_unk0x08;
    CDaviRCPtr<CUnkBatchData> m_unk0x0c;
    int m_unk0x10;
};

CBatchGeom::CBatchGeom()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a9850
// CBatchGeom::`scalar deleting destructor'

// An interface of the video library: only its release is used here.
class CUnkVideoInterface {
public:
    virtual long __stdcall QueryInterface(const void* p_id, void** p_object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

// VTABLE: KNIGHTRIDER 0x00613c90
class CDaviVideoPlayerPC : public CDaviObjectVirtual {
public:
    CDaviVideoPlayerPC();
    virtual ~CDaviVideoPlayerPC()
    {
        if (m_unk0x20) {
            m_unk0x20->Release();
            m_unk0x20 = 0;
        }
        if (m_unk0x1c) {
            m_unk0x1c->Release();
            m_unk0x1c = 0;
        }
        if (m_unk0x18) {
            m_unk0x18->Release();
            m_unk0x18 = 0;
        }
        if (m_unk0x14) {
            m_unk0x14->Release();
            m_unk0x14 = 0;
        }
    }

    int m_unk0x04;
    bool m_unk0x08;
    bool m_unk0x09;
    int m_unk0x0c[2];
    CUnkVideoInterface* m_unk0x14;
    CUnkVideoInterface* m_unk0x18;
    CUnkVideoInterface* m_unk0x1c;
    CUnkVideoInterface* m_unk0x20;
};

// FUNCTION: KNIGHTRIDER 0x004e23e0
CDaviVideoPlayerPC::CDaviVideoPlayerPC()
    : m_unk0x04(0), m_unk0x08(false), m_unk0x09(false), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e2400
// CDaviVideoPlayerPC::`scalar deleting destructor'

// What the cell's second pointer counts; its release does not mark the count.
class CUnkCellPart {
public:
    virtual ~CUnkCellPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00611a0c
class CDaviMenuControlEditGridCell : public CDaviObjectVirtual {
public:
    CDaviMenuControlEditGridCell();
    virtual ~CDaviMenuControlEditGridCell()
    {
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }

    int m_unk0x04;
    CDaviRCPtr<CDaviRC> m_unk0x08;
    CDaviRCPtr<CUnkCellPart> m_unk0x0c;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlEditGridCell::CDaviMenuControlEditGridCell()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00497ac0
// CDaviMenuControlEditGridCell::`scalar deleting destructor'
