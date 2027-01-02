// Taking a holder out of the row of a shadowed point. All names are ours. shadow_entries.cpp has the rest of that class.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"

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
    __forceinline void ReleaseByCall()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    // As Release(), with DeleteThis() put in place. The original has both in one function.
    __forceinline void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    CUnkEntryUsed* m_used; // 0x08
};

struct CUnkHeldUser {
    void operator=(CUnkEntryUser* p_user)
    {
        if (p_user) {
            p_user->AddRef();
        }
        if (m_user) {
            m_user->ReleaseByCall();
        }
        m_user = p_user;
    }

    void Take(CUnkEntryUser* p_user)
    {
        if (p_user) {
            p_user->AddRef();
        }
        if (m_user) {
            m_user->ReleaseInPlace();
        }
        m_user = p_user;
    }

    CUnkEntryUser* operator->() const { return m_user; }
    CUnkEntryUser* Get() const { return m_user; }

    ~CUnkHeldUser()
    {
        if (m_user) {
            m_user->ReleaseInPlace();
        }
    }

    CUnkEntryUser* m_user; // 0x00
};

// A held user of a shadow: only a user that has something to use is kept.
struct CUnkHolderBase {
    CUnkEntryUsed* Object() const { return m_held.m_user->m_used; }
    CUnkEntryUsed* Used() const { return !m_held.m_user ? 0 : Object(); }
    ~CUnkHolderBase()
    {
        CUnkEntryUser* user = m_held.m_user;
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CUnkHeldUser m_held; // 0x00
};

struct CUnkShadowHolder : public CUnkHolderBase {
    void operator=(const CUnkShadowHolder& p_other)
    {
        if (&p_other != this) {
            if (!p_other.Used()) {
                m_held = static_cast<CUnkEntryUser*>(0);
            }
            else {
                m_held.Take(p_other.m_held.Get());
            }
        }
    }
};

// The same, as 0x004ab780 has it: there the second release is a call too.
struct CUnkCalledHolder : public CUnkHolderBase {
    void operator=(const CUnkCalledHolder& p_other)
    {
        if (&p_other != this) {
            if (!p_other.Used()) {
                m_held = static_cast<CUnkEntryUser*>(0);
            }
            else {
                m_held = p_other.m_held.Get();
            }
        }
    }
};

class CUnkShadowHolders {
public:
    void Unk0x004ab780(CUnkEntryUsed* p_used);

    char m_unk0x00[0x30];
    DaviArray<CUnkCalledHolder> m_holders; // 0x30
};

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

// TEMPLATE: KNIGHTRIDER 0x004a8df0
// DaviArray<CUnkShadowHolder>::Remove

template class DaviArray<CUnkShadowHolder>;
