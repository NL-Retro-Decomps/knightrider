// How the loader of the race menu windows asks for one. CRaceMenuStateWindowLoader is the game's name (from its
// RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkHeld : public CDaviRC {};

struct CUnkPlace {
    CUnkPlace() {}
    void operator=(const CUnkPlace& p_other)
    {
        x = p_other.x;
        y = p_other.y;
        z = p_other.z;
    }

    float x, y, z;
};

struct CUnkWindowRequest {
    CUnkPlace m_place;
    CUnkHeld* m_held;
    void* m_loader;
};

class CRaceMenuWindow;

class CUnkWindowOpener {
public:
    CRaceMenuWindow* Unk0x0051dcc0(void* p_unk); // cast_getters.cpp
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

struct CUnkScreen {
    char m_unk0x00[4];
    CDaviRCPtr<CUnkHeld> m_shown; // 0x04
    CDaviRCPtr<CUnkHeld> Shown() const { return m_shown; }
};

struct CUnkScreenOwner {
    char m_unk0x00[0x28];
    CUnkScreen* m_screen; // 0x28
};

class CRaceMenuStateWindowLoader : public CUnkCallee0x004be8a0 {
public:
    void Unk0x0051da70(const CUnkPlace* p_place);

    char m_unk0x00[0x14];
    bool m_asked; // 0x14
    char m_unk0x15[0x13];
    CUnkScreenOwner* m_owner; // 0x28
    int m_unk0x2c;
    CUnkWindowOpener* m_opener; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051da70
void CRaceMenuStateWindowLoader::Unk0x0051da70(const CUnkPlace* p_place)
{
    CUnkWindowRequest request;
    request.m_held = m_owner->m_screen->Shown().Get();
    request.m_place = *p_place;
    request.m_loader = this;
    m_opener->Unk0x0051dcc0(&request);
    Unk0x004be8a0(3, CDaviRCPtr<CUnkHeld>());
    m_asked = true;
}
