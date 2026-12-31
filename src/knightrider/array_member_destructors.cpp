// Deleting destructors of classes with arrays of pointers that release their elements. The class names are the
// game's (from its RTTI); the member names are ours and many types are not known. The constructors have no
// address: they are only here so that the compiler writes the virtual tables.

// The elements' release calls CDaviRC::DeleteThis.
#define DAVI_RC_CALLS_DELETE_THIS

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

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
};


class CAppTargetTracker : public CDaviObjectVirtual {
public:
    CAppTargetTracker();

    int m_unk0x04;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
};

CAppTargetTracker::CAppTargetTracker()
{
}

// The linker kept one copy for this class, CEffectEventTranslationList and CDaviPropertyChanger.
// SYNTHETIC: KNIGHTRIDER 0x004efd90
// CAppTargetTracker::`scalar deleting destructor'

class Daemon {
public:
    class CFunctionCall : public CDaviRC {
    public:
        CFunctionCall();

        int m_unk0x08;
        DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x0c;
    };
};

Daemon::CFunctionCall::CFunctionCall()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005556d0
// Daemon::CFunctionCall::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006133b4
class CDaviMemoryCardManager : public CDaviRC {
public:
    CDaviMemoryCardManager();
    virtual ~CDaviMemoryCardManager() {}

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
};

CDaviMemoryCardManager::CDaviMemoryCardManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004bff80
// CDaviMemoryCardManager::`scalar deleting destructor'

class CUnkIdEntry;
int Unk0x004a9cf0(CDaviRCPtr<CUnkIdEntry> p_entry, const unsigned int& p_key); // small_families.cpp

struct CUnkSortedEntries {
    CUnkSortedEntries()
        : m_unk0x0c(0), m_compare(reinterpret_cast<void (*)()>(Unk0x004a9cf0)), m_sorted(true)
    {
    }

    DaviArray<CDaviRCPtr<CDaviRC> > m_items; // 0x00
    int m_unk0x0c;
    void (*m_compare)(); // 0x10
    bool m_sorted;       // 0x14
};

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

struct CUnkReach {
    CUnkReach() : m_centre(g_unk0x0065ce60), m_radius(0) {}

    CUnkTriple3 m_centre; // 0x00
    float m_radius;       // 0x0c
};

// VTABLE: KNIGHTRIDER 0x006129b0
class CBatchMgr : public CDaviRC {
public:
    CBatchMgr(int p_unk, void* p_source, CUnkCounted* p_unk0x3c);
    virtual ~CBatchMgr() {}

    void Unk0x004a9dc0(void* p_source);

    CUnkSortedEntries m_entries; // 0x08
    int m_unk0x20;
    int m_unk0x24;
    bool m_unk0x28;
    CUnkReach m_reach; // 0x2c
    CDaviRCPtr<CUnkCounted> m_unk0x3c;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004a9dc0
void CBatchMgr::Unk0x004a9dc0(void* p_source)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004a9c70
CBatchMgr::CBatchMgr(int p_unk, void* p_source, CUnkCounted* p_unk0x3c)
    : m_unk0x20(0), m_unk0x24(p_unk), m_unk0x28(false), m_unk0x3c(p_unk0x3c)
{
    if (p_source) {
        Unk0x004a9dc0(p_source);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004a9d30
// CBatchMgr::`scalar deleting destructor'

class CVehicleUpdateStateBase {
public:
    class CNodeCulling : public CDaviRC {
    public:
        CNodeCulling();

        DaviArray<CDaviRCPtr<CUnkCounted> > m_unk0x08;
        char m_unk0x14[4];
        DaviString m_unk0x18;
    };
};

CVehicleUpdateStateBase::CNodeCulling::CNodeCulling()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005153b0
// CVehicleUpdateStateBase::CNodeCulling::`scalar deleting destructor'
