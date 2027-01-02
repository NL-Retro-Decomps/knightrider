// An event of a particle that gives its effect another launch pad. CEffectParticleLaunchPadPoint,
// CEffectParticleLaunchPadParticle and CEffectParticleSystemSettings are the game's names (from its RTTI); members,
// functions and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// The linker kept one copy of equal functions: the growth of the ini sections and the reserving of
// row_growth_and_walks.cpp.
struct IniSection;
class CUnkRowObject;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

struct CUnkMatrix33 {
    float m_entry[3][3];
};
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

struct CUnkPlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPlacement0x004f1cd0;

struct CUnkPlacement {
    CUnkPlacement() {}

    CUnkMatrix33 m_turn; // 0x00
    CUnkPlace m_place;   // 0x24
    float m_scale;       // 0x30
};

class CUnkCloner;

class CUnkCopyHolder {
public:
    void Unk0x004f1420(CUnkCloner* p_source, int p_unk); // leaf_methods_four.cpp: takes a copy of the curve
};

class CEffectParticleLaunchPad : public CDaviRC {
public:
    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void Start(CUnkCloner* p_curve, int p_unk)
    {
        reinterpret_cast<CUnkCopyHolder*>(this)->Unk0x004f1420(p_curve, p_unk);
    }

    char m_unk0x08[0x80 - 0x08];
    bool m_unk0x80; // 0x80
    char m_unk0x81[0x88 - 0x81];
};

// At a place that does not move.
class CEffectParticleLaunchPadPoint : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadPoint(
        const CUnkPlacement0x004f1cd0& p_placement, CDaviRC* p_shown, CDaviRC* p_data); // leaf_constructors_targets.cpp

    char m_unk0x88[0xc0 - 0x88];
};

// At a particle, so it moves along.
class CEffectParticleLaunchPadParticle : public CEffectParticleLaunchPad {
public:
    CEffectParticleLaunchPadParticle(CDaviRC* p_particle, CDaviRC* p_unk); // launch_pad_deleting_destructors.cpp

    char m_unk0x88[0xc0 - 0x88];
};

class CEffectParticle : public CDaviRC {
public:
    char m_unk0x08[0x14 - 0x08];
    CUnkPlace m_place; // 0x14
};

// As DaviArray. The original puts the adding in place in two ways.
struct CUnkPadRow {
    void Add(const CDaviRCPtr<CEffectParticleLaunchPad>& p_pad)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CEffectParticleLaunchPad>(p_pad);
        m_count++;
    }

    void AddByCalls(const CDaviRCPtr<CEffectParticleLaunchPad>& p_pad)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CEffectParticleLaunchPad>(p_pad);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CEffectParticleSystemSettings {
public:
    char m_unk0x00[0x10];
    int m_unk0x10;       // 0x10
    CUnkCloner* m_curve; // 0x14
    char m_unk0x18[0xa4 - 0x18];
    CUnkPadRow m_pads; // 0xa4
};

struct CUnkPadEffect {
    char m_unk0x00[0xe0];
    CEffectParticleSystemSettings* m_settings; // 0xe0
};

struct CUnkPadTarget {
    char m_unk0x00[0x08];
    CUnkPadEffect* m_effect; // 0x08
};

// The counting of a CDaviRC, with the deleting in place.
class CUnkInPlace {
public:
    virtual ~CUnkInPlace();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer that has the deleting in place.
struct CUnkPadInPlace {
    CUnkPadInPlace(CEffectParticleLaunchPad* p_pad) : m_object(p_pad)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPadInPlace()
    {
        if (m_object) {
            reinterpret_cast<CUnkInPlace*>(m_object)->Release();
        }
    }

    CEffectParticleLaunchPad* m_object;
};

class CUnkTaggedWorker {
public:
    void Unk0x004f5e90(int p_a, int p_b, int p_c, int p_d);

    CEffectParticleSystemSettings* Settings() const { return m_target->m_effect->m_settings; }

    char m_unk0x00[0x0c];
    int m_kind; // 0x0c: 1 for a place, 2 for the particle itself
    int m_tag;  // 0x10
    char m_unk0x14[0x1c - 0x14];
    CUnkPadTarget* m_target; // 0x1c
    CDaviRC* m_padSettings;  // 0x20
};

// Gives the effect of this event a launch pad at the particle that the event is about (the second argument), or at the
// place where that is now. The other arguments are not used. Does not match yet: when the second argument is loaded, and
// registers.
// FUNCTION: KNIGHTRIDER 0x004f5e90
void CUnkTaggedWorker::Unk0x004f5e90(int p_a, int p_b, int p_c, int p_d)
{
    switch (m_kind) {
    case 2: {
        CEffectParticleLaunchPad* pad = new CEffectParticleLaunchPadParticle(reinterpret_cast<CDaviRC*>(p_b), m_padSettings);
        CEffectParticleSystemSettings* settings = Settings();
        pad->Start(settings->m_curve, settings->m_unk0x10);
        pad->m_unk0x80 = true;
        settings->m_pads.Add(reinterpret_cast<const CDaviRCPtr<CEffectParticleLaunchPad>&>(
            static_cast<const CUnkPadInPlace&>(CUnkPadInPlace(pad))));
        break;
    }
    case 1: {
        CEffectParticle* particle = reinterpret_cast<CEffectParticle*>(p_b);
        CUnkPlacement placement;
        placement.m_place = particle->m_place;
        placement.m_turn = g_unk0x0065cee0;
        placement.m_scale = 1.0f;
        CEffectParticleLaunchPad* pad = new CEffectParticleLaunchPadPoint(
            reinterpret_cast<const CUnkPlacement0x004f1cd0&>(placement), particle, m_padSettings);
        CEffectParticleSystemSettings* settings = Settings();
        pad->Start(settings->m_curve, settings->m_unk0x10);
        pad->m_unk0x80 = true;
        settings->m_pads.AddByCalls(pad);
        break;
    }
    }
}
