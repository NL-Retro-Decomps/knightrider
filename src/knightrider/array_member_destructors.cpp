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

// VTABLE: KNIGHTRIDER 0x006129b0
class CBatchMgr : public CDaviRC {
public:
    CBatchMgr();
    virtual ~CBatchMgr() {}

    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x08;
    char m_unk0x14[0x28];
    CDaviRCPtr<CUnkCounted> m_unk0x3c;
};

CBatchMgr::CBatchMgr()
{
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
