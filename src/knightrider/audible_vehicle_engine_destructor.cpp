// The destructor of the audible vehicle engine. The class names are the game's (from its RTTI and the names of
// its templates); the member and helper names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

// CDaviRC, with its release only declared: the original calls it here.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void Release();

    int m_refs; // 0x04
};

class CFixedProperty;

// The destructor of this pointer is a call in the original; emptying it is not.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void Empty()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
        m_object = 0;
    }

    CFixedProperty* m_object;
};

struct CUnkEngineCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkEngineUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkEngineCount* m_uses; // 0x04
};

struct CUnkEngineUser {
    int m_unk0x00[2];
    CUnkEngineUsed* m_used; // 0x08
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkEngineRef {
    ~CUnkEngineRef()
    {
        CUnkEngineUser* user = reinterpret_cast<CUnkEngineUser*>(m_user.m_object);
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CFixedProperty> m_user;
};

struct IniEntry;

// The clearing of this row is a call in the original: it is only declared here.
template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    IniEntry** m_items;
    int m_count;
    int m_capacity;
};

class CUnkEngineSound {
public:
    virtual ~CUnkEngineSound();
};

// VTABLE: KNIGHTRIDER 0x00614b18
class CAudibleVehicleEngine : public CDaviObjectVirtual {
public:
    virtual ~CAudibleVehicleEngine();

    int m_unk0x04[2];
    DaviString m_unk0x0c;
    char m_unk0x10[0x18 - 0x0c - sizeof(DaviString)];
    DaviArray<int> m_unk0x18;
    DaviArray<CUnkEngineSound*> m_sounds; // 0x24
    int m_unk0x30[10];
    DaviArray<int> m_unk0x58;
    DaviArray<int> m_unk0x64;
    DaviArray<IniEntry*> m_unk0x70;
    CUnkEngineRef m_unk0x7c;
};

// FUNCTION: KNIGHTRIDER 0x004fd2b0
CAudibleVehicleEngine::~CAudibleVehicleEngine()
{
    for (int i = 0; i < m_sounds.Count(); i++) {
        delete m_sounds[i];
    }
    m_sounds.Clear(true);
    m_unk0x7c.m_user.Empty();
}

// SYNTHETIC: KNIGHTRIDER 0x004fd290
// CAudibleVehicleEngine::`scalar deleting destructor'
