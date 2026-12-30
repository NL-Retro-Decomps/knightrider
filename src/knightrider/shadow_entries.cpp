// The row of shadow entries of an object, and how it is emptied. The names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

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
