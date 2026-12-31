// A point with shadows of its own. A file of its own: here the original puts the release of a user in place, unlike
// in shadow_entries.cpp. The names are ours.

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

// VTABLE: KNIGHTRIDER 0x00612a04
class CUnkShadowedPoint {
public:
    CUnkShadowedPoint();
    virtual ~CUnkShadowedPoint();

    char m_unk0x04[0x2c];
    DaviArray<CUnkShadowHolder> m_holders;     // 0x30
    CDaviRCPtr<CUnkPlainShadow> m_shape;       // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004ab600
CUnkShadowedPoint::~CUnkShadowedPoint()
{
}
