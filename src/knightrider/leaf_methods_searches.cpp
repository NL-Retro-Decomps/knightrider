// Small searches, a camera's release and the constructor of a vehicle effect. The class names that are not the
// game's RTTI names, and all member names, are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnk0x004ba780 {
public:
    bool Unk0x004ba780();
};

class CUnk0x004ffb60 {
public:
    bool Unk0x004ffb60();

    char m_unk0x000[0x1ac];
    CUnk0x004ba780** m_items; // 0x1ac
    int m_count;              // 0x1b0
};

// FUNCTION: KNIGHTRIDER 0x004ffb60
bool CUnk0x004ffb60::Unk0x004ffb60()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (!m_items[i]->Unk0x004ba780()) {
            return false;
        }
    }
    return true;
}

struct CUnkNamed0x0051c700 {
    char m_unk0x00[0x48];
    int m_key; // 0x48
};

class CUnk0x0051c700 {
public:
    CUnkNamed0x0051c700* Unk0x0051c700(int p_key);

    char m_unk0x00[0x24];
    CUnkNamed0x0051c700** m_items; // 0x24
    int m_count;                   // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0051c700
CUnkNamed0x0051c700* CUnk0x0051c700::Unk0x0051c700(int p_key)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->m_key == p_key) {
            return m_items[i];
        }
    }
    return 0;
}

class CAppCameraPropertyFollowVehicle {
public:
    void Unk0x004031c0(int p_unused);

    char m_unk0x00[0x28];
    CDaviRCPtr<CDaviRC> m_unk0x28;
    CDaviRCPtr<CDaviRC> m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x004031c0
void CAppCameraPropertyFollowVehicle::Unk0x004031c0(int p_unused)
{
    m_unk0x2c = 0;
    m_unk0x28 = 0;
}

class CLeaf0x00481750 {
public:
    CLeaf0x00481750() { Unk0x00481750(); }
    CLeaf0x00481750* Unk0x00481750();

    int m_unk0x00[4];
};

// VTABLE: KNIGHTRIDER 0x00615210
class CVehicleEffect : public CDaviRC {
public:
    CVehicleEffect();
    virtual ~CVehicleEffect();

    bool m_unk0x08;
    CLeaf0x00481750 m_unk0x0c[4];
};

// FUNCTION: KNIGHTRIDER 0x0050e160
CVehicleEffect::CVehicleEffect() : m_unk0x08(false)
{
}
