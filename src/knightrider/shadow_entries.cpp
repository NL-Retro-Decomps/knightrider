// The row of shadow entries of an object, and how it is emptied. The names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty : public CDaviRC {};

#pragma auto_inline(off)

// A counted object without the -1 on its release.
class CUnkPlainShadow {
public:
    virtual ~CUnkPlainShadow();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkEntryCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkEntryUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkEntryCount* m_uses; // 0x04
};

class CUnkEntryUser : public CDaviRC {
public:
    CUnkEntryUsed* m_used; // 0x08
};

struct CUnkShadowEntry {
    ~CUnkShadowEntry()
    {
        CUnkEntryUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkPlainShadow> m_shadow; // 0x00
    int m_unk0x04;
    CDaviRCPtr<CUnkEntryUser> m_user; // 0x08
};

class CUnkShadowEntries {
public:
    void Unk0x004b6200();

    char m_unk0x00[0x2c];
    DaviArray<CUnkShadowEntry*> m_entries; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004b6200
void CUnkShadowEntries::Unk0x004b6200()
{
    for (int i = 0; i < m_entries.Count(); i++) {
        delete m_entries[i];
    }
    m_entries.Clear(false);
}

// A held user of a shadow: only a user that has something to use is kept.
struct CUnkShadowHolder {
    CUnkEntryUsed* Object() const { return m_user.Get()->m_used; }
    CUnkEntryUsed* Used() const { return !m_user.Get() ? 0 : Object(); }
    void operator=(const CUnkShadowHolder& p_other)
    {
        CUnkEntryUser* user = p_other.m_user.Get();
        if (user && user->m_used) {
            m_user = user;
        }
        else {
            m_user = 0;
        }
    }
    ~CUnkShadowHolder()
    {
        CUnkEntryUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkEntryUser> m_user;
};

class CUnkShadowHolders {
public:
    void Unk0x004ab780(CUnkEntryUsed* p_used);

    char m_unk0x00[0x30];
    DaviArray<CUnkShadowHolder> m_holders; // 0x30
};

// Does not match yet: registers, and the row is emptied by other code.
// FUNCTION: KNIGHTRIDER 0x004ab780
void CUnkShadowHolders::Unk0x004ab780(CUnkEntryUsed* p_used)
{
    int i;
    for (i = 0; i < m_holders.Count(); i++) {
        if (m_holders[i].Used() == p_used) {
            break;
        }
    }
    if (i < m_holders.Count()) {
        m_holders.Remove(i, 1);
    }
}

// Does not match yet: other calls are put in place.
// TEMPLATE: KNIGHTRIDER 0x004a8df0
// DaviArray<CUnkShadowHolder>::Remove

void Unk0x004a8df0(DaviArray<CUnkShadowHolder>& p_row, int p_index, int p_count)
{
    p_row.Remove(p_index, p_count);
}

template class DaviArray<CUnkShadowHolder>;

// VTABLE: KNIGHTRIDER 0x00612a04
class CUnkShadowedPoint {
public:
    CUnkShadowedPoint();
    virtual ~CUnkShadowedPoint() {}

    char m_unk0x04[0x2c];
    DaviArray<CUnkShadowHolder> m_holders;     // 0x30
    CDaviRCPtr<CUnkPlainShadow> m_shape;       // 0x3c
};

// SYNTHETIC: KNIGHTRIDER 0x004ab550
// CUnkShadowedPoint::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkShadowedPoint::CUnkShadowedPoint()
{
}

// The effect hull of a vehicle, as far as its destructor shows it.
class CUnkHullEffect : public CDaviObjectVirtual {
public:
    CUnkHullEffect();

    int m_unk0x04;
    CDaviRCPtr<CUnkPlainShadow> m_owner;              // 0x08
    char m_unk0x0c[0x14];
    CDaviRCPtr<CUnkPlainShadow> m_shape;              // 0x20
    DaviArray<CDaviRCPtr<CFixedProperty> > m_values;  // 0x24
    CUnkShadowHolder m_holder;                        // 0x30
};

// SYNTHETIC: KNIGHTRIDER 0x0050e3d0
// CUnkHullEffect::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkHullEffect::CUnkHullEffect()
{
}
