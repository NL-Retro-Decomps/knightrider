// A cone effect is made for an object and added to the effects of the manager. CDaviRaceChunkVizMgr and
// CDaviChunkEffectCone are the game's names (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkCounted;

class CUnkConeCounted {
public:
    virtual ~CUnkConeCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer that deletes without marking the count.
struct CUnkConeObjectRef {
    ~CUnkConeObjectRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkConeCounted* m_object; // 0x00
};

class CUnkHolder0x004b6e20 : public CDaviRC {
public:
    CUnkHolder0x004b6e20(CUnkCounted* p_object); // tiny_methods.cpp

    CUnkConeObjectRef m_object; // 0x08
    char m_unk0x0c[0x28 - 0x0c];
};

class CUnkConeNode {
public:
    void Unk0x005793e0(CUnkConeCounted* p_object);
};

struct CUnkConePart {
    char m_unk0x00[0x24];
    CUnkConeNode* m_node; // 0x24
    bool m_attached;      // 0x28
};

struct CUnkConeLayer {
    char m_unk0x00[0x08];
    CUnkConePart** m_parts; // 0x08
    int m_count;            // 0x0c
};

// SYNTHETIC: KNIGHTRIDER 0x004b34d0
// CDaviChunkEffectCone::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00612a80
class CDaviChunkEffectCone : public CUnkHolder0x004b6e20 {
public:
    CDaviChunkEffectCone(CUnkCounted* p_object) : CUnkHolder0x004b6e20(p_object) {}
    virtual ~CDaviChunkEffectCone()
    {
        int count = m_layers.Count();
        for (int i = 0; i < count; i++) {
            CUnkConeLayer* layer = m_layers[i];
            int parts = layer->m_count;
            for (int j = 0; j < parts; j++) {
                CUnkConePart* part = layer->m_parts[j];
                if (part->m_attached && part->m_node) {
                    part->m_node->Unk0x005793e0(m_object.m_object);
                }
            }
        }
        m_layers.Clear(false);
    }

    DaviArray<CUnkConeLayer*> m_layers; // 0x28
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// The row of the effects, as DaviArray with everything put in place.
struct CUnkConeRow {
    void Add(const CDaviRCPtr<CDaviChunkEffectCone>& p_effect)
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
        new (m_items + m_count) CDaviRCPtr<CDaviChunkEffectCone>(p_effect);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

struct CUnkConeOwner {
    char m_unk0x00[0x48];
    CUnkConeRow m_effects; // 0x48
};

class CDaviRaceChunkVizMgr {
public:
    CDaviChunkEffectCone* Unk0x004b0c80(CUnkCounted* p_object);

    char m_unk0x00[0x14];
    CUnkConeOwner* m_owner; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004b0c80
CDaviChunkEffectCone* CDaviRaceChunkVizMgr::Unk0x004b0c80(CUnkCounted* p_object)
{
    CUnkConeOwner* owner = m_owner;
    CDaviRCPtr<CDaviChunkEffectCone> effect(new CDaviChunkEffectCone(p_object));
    owner->m_effects.Add(effect);
    return effect.Get();
}
