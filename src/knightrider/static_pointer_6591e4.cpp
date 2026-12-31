// The counted pointer to the sky of the static camera properties, a static member: set to 0 before main and released
// when the program ends, behind a bit of a guard byte. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

struct CUnkEntryCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkSkyUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkEntryCount* m_uses; // 0x04
};

class CUnkSky : public CDaviRC {
public:
    CUnkSkyUsed* m_used; // 0x08
};

template <>
inline CDaviRCPtr<CUnkSky>::~CDaviRCPtr()
{
    if (m_object) {
        CUnkSkyUsed* used = m_object->m_used;
        if (used && used->m_uses && used->m_uses->m_count - 1 == 1) {
            used->Unk0x00(used->m_uses->m_count - 1);
        }
    }
    if (m_object) {
        m_object->Release();
    }
}

class CUnkSkyStatics {
public:
    static CDaviRCPtr<CUnkSky> s_sky;
};

// GLOBAL: KNIGHTRIDER 0x006591e4
// CUnkSkyStatics::s_sky
CDaviRCPtr<CUnkSky> CUnkSkyStatics::s_sky;

// The guard byte that the destructor tests. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065911a
// $S4
