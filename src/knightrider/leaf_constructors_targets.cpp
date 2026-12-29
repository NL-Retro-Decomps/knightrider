// Constructors of a launch pad point, a target and a small record. CEffectParticleLaunchPadPoint and CGOTarget are
// the game's names (from its RTTI); the member names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPad(CDaviRC* p_data);
    virtual ~CEffectParticleLaunchPad();

    char m_unk0x04[0x84];
};

struct CUnkPlacement0x004f1cd0 {
    float m_values[13];
};

// VTABLE: KNIGHTRIDER 0x00614584
class CEffectParticleLaunchPadPoint : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadPoint(const CUnkPlacement0x004f1cd0& p_placement, CDaviRC* p_shown, CDaviRC* p_data);
    virtual ~CEffectParticleLaunchPadPoint();

    CUnkPlacement0x004f1cd0 m_placement; // 0x88
    CDaviRCPtr<CDaviRC> m_shown;         // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x004f1cd0
CEffectParticleLaunchPadPoint::CEffectParticleLaunchPadPoint(
    const CUnkPlacement0x004f1cd0& p_placement, CDaviRC* p_shown, CDaviRC* p_data)
    : CEffectParticleLaunchPad(p_data), m_placement(p_placement), m_shown(p_shown)
{
}

struct CUnkTriple0x005137a0 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkRecord0x005137a0 {
    CUnkRecord0x005137a0(const CUnkTriple0x005137a0& p_place, const DaviString& p_name, int p_kind, int p_value);

    int m_kind;
    int m_unk0x04;
    DaviString m_name;             // 0x08
    CUnkTriple0x005137a0 m_place; // 0x0c
    int m_value;                   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x005137a0
CUnkRecord0x005137a0::CUnkRecord0x005137a0(
    const CUnkTriple0x005137a0& p_place, const DaviString& p_name, int p_kind, int p_value)
    : m_kind(p_kind), m_unk0x04(0), m_name(p_name), m_place(p_place), m_value(p_value)
{
}
