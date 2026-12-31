// A vehicle's object in the physics world is made, and set where the vehicle is when that differs from where the
// object was made. The names are ours.

#include "davi_string.h"

#pragma auto_inline(off)

struct CUnkShapeVector {
    float m_x;
    float m_y;
    float m_z;

    bool operator!=(const CUnkShapeVector& p_other) const
    {
        return m_x != p_other.m_x || m_y != p_other.m_y || m_z != p_other.m_z;
    }
};

struct CUnkShapeTurn {
    float m_entries[9];

    bool Unk0x005b2be0(const CUnkShapeTurn& p_other) const;
};

extern CUnkShapeTurn g_unk0x0065cee0; // small_vectors.cpp: not turned

struct CUnkShapeModel {
    char m_unk0x00[0x84];
    CUnkShapeVector m_place; // 0x84
};

struct CUnkShapeSource {
    char m_unk0x00[0x18];
    CUnkShapeModel* m_model; // 0x18
    char m_unk0x1c[0x84 - 0x1c];
    CUnkShapeVector m_place; // 0x84
};

struct CUnkShapeTarget {
    char m_unk0x00[0x18];
    CUnkShapeSource* m_source; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkShapeTurn m_startTurn; // 0x2c
    CUnkShapeVector m_centre; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkShapeTurn m_turn;    // 0x60
    CUnkShapeVector m_place; // 0x84
};

struct CUnkShapeOwner {
    CUnkShapeTarget* Target() const
    {
        if (m_hasTarget) {
            return m_target;
        }
        return 0;
    }

    char m_unk0x00[0x94];
    bool m_hasTarget;          // 0x94
    CUnkShapeTarget* m_target; // 0x98
};

class CUnkMade {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void Unk0x14(const CUnkShapeVector* p_place, const CUnkShapeTurn* p_turn);
    virtual void v18();
    virtual void Unk0x1c(int p_unk, const CUnkShapeVector* p_centre);
};

// sound_sources_and_lookups.cpp
class CUnkShapeWorld {
public:
    CUnkMade* Unk0x004d0ee0(const DaviString& p_name);
    CUnkMade* Unk0x004d0f50(const DaviString& p_name, int p_unk0, int p_unk1);
};

struct CUnkShapeLevel {
    CUnkShapeWorld* World() const { return m_world; }

    char m_unk0x00[0x40];
    CUnkShapeWorld* m_world; // 0x40
};

class CUnkShapeMaker {
public:
    void Unk0x004bbf20(void* p_level);
    void Unk0x004c0860(void* p_level);

    CUnkShapeTarget* Target() const { return m_owner->Target(); }

    char m_unk0x00[4];
    CUnkShapeOwner* m_owner; // 0x04
    char m_unk0x08[4];
    int m_unk0x0c;    // 0x0c
    char m_unk0x10[4];
    CUnkMade* m_made; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004bbf20
void CUnkShapeMaker::Unk0x004bbf20(void* p_level)
{
    CUnkShapeTarget* target = Target();
    {
        DaviString name("RealObject");
        m_made = static_cast<CUnkShapeLevel*>(p_level)->World()->Unk0x004d0f50(name, m_unk0x0c, reinterpret_cast<int>(&target->m_centre));
    }

    CUnkShapeSource* source = target->m_source;
    if (source && source->m_model) {
        if (Target()->m_centre != source->m_place ||
            !Target()->m_turn.Unk0x005b2be0(g_unk0x0065cee0)) {
            m_made->Unk0x14(&Target()->m_place, &Target()->m_turn);
        }
    }
}

// The same for a vehicle, which is always put in place.
// FUNCTION: KNIGHTRIDER 0x004c0860
void CUnkShapeMaker::Unk0x004c0860(void* p_level)
{
    {
        DaviString name("VehicleObject");
        m_made = static_cast<CUnkShapeLevel*>(p_level)->World()->Unk0x004d0ee0(name);
    }
    m_made->Unk0x1c(m_unk0x0c, &Target()->m_centre);
    m_made->Unk0x14(&Target()->m_centre, &Target()->m_startTurn);
}

// STUB: KNIGHTRIDER 0x005b2be0
bool CUnkShapeTurn::Unk0x005b2be0(const CUnkShapeTurn& p_other) const
{
    return false;
}
