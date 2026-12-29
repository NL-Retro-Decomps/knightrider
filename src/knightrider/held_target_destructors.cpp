// Destructors of references that delete what they hold when only they and one other still use it, and of the follow
// vehicle camera property, which has two of them. CAppCameraPropertyFollowVehicle is the game's name (from its
// RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkUseCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkUseCount* m_uses; // 0x04
};

class CUnkUser : public CDaviRC {
public:
    CUnkUsed* m_used; // 0x08
};

struct CUnkTargetRef {
    ~CUnkTargetRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkUser> m_user;
};

struct CUnk0x00509d40 {
    ~CUnk0x00509d40();

    CUnkTargetRef m_target;
};

// FUNCTION: KNIGHTRIDER 0x00509d40
CUnk0x00509d40::~CUnk0x00509d40()
{
}
