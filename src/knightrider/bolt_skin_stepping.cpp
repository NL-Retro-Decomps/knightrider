// Making and moving the skins of a bolt effect: strips of triangles of which each follows the one before it.
// CEffectBolt and NiTriStrips are the game's names (from its RTTI); members, functions and the other names are ours.

#include "bolt_effect.h"

#include <string.h>

extern const float g_unk0x0060e420; // 1.0

// A colour that is put together in place.
struct CUnkSkinTint {
    CUnkSkinTint() {}
    CUnkSkinTint(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkSkinColour : public CUnkSkinTint {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f); // the library's

    void operator=(const CUnkSkinTint& p_tint) { *static_cast<CUnkSkinTint*>(this) = p_tint; }
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005f6fd0
// CUnkSkinColour::CUnkSkinColour

CUnkSkinColour::CUnkSkinColour(float p_r, float p_g, float p_b, float p_a)
{
}
#pragma auto_inline(on)

struct CUnkSkinPlace {
    CUnkSkinPlace() {}

    float m_u;
    float m_v;
};

CUnkBall Unk0x004ed650(const CUnkVector3& p_from, const CUnkVector3& p_to); // vectors_and_motions.cpp
void Unk0x00574250(void* p_sound, int p_first, int p_on, int p_last);       // leaf_methods_three.cpp

struct CUnkCarrier;
int Unk0x0048e800(CUnkCarriedList* p_from, CUnkCarrier* p_to); // row_growth_and_walks.cpp

// NetImmerse's property for the colours of the corners; its table is in lazy_properties.cpp.
class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

// Makes the skins that are not there yet. The first skin follows the path at each step; each other one takes the
// corners of the skin before it, as often as its frequency says.
// FUNCTION: KNIGHTRIDER 0x004ed060
void CEffectBolt::Unk0x004ed060(
    float p_time, const CUnkVector3& p_from, const CUnkVector3& p_to, const CUnkVector3& p_view)
{
    for (int i = m_skinCount - 1; i >= 0; i--) {
        if (m_skins[i].m_shape == 0) {
            int strips = 1;
            int points = m_pointCount * 2;
            int triangles = points - 2;
            if (!m_single) {
                strips = m_pointCount - 1;
                points += m_pointCount * 2 - 4;
            }
            CUnkVector3* places = new CUnkVector3[points];
            CUnkSkinColour* colours = new CUnkSkinColour[points];
            CUnkSkinPlace* textures = new CUnkSkinPlace[points];
            short* lengths = new short[strips];
            unsigned short* indices = new unsigned short[points];
            if (m_single) {
                lengths[0] = points;
            }
            else {
                for (int j = 0; j < strips; j++) {
                    lengths[j] = 4;
                }
            }
            for (int k = 0; k < points; k++) {
                indices[k] = k;
                colours[k] = CUnkSkinTint(1.0f, 0.5f, 0.5f, 1.0f);
                switch (k % 2) {
                case 0:
                    textures[k].m_u = 0.0f;
                    textures[k].m_v = 0.0f;
                    break;
                case 1:
                    textures[k].m_u = 1.0f;
                    textures[k].m_v = 0.0f;
                    break;
                }
            }
            Unk0x004edd20(places, m_path, p_view);
            m_skins[i].m_shape = reinterpret_cast<CUnkOwnCounted*>(
                new NiTriStrips(points, places, 0, colours, textures, triangles, strips, lengths, indices));
            Unk0x00574250(m_skins[i].m_shape.m_object, 4, 1, 0);
            CUnkSkinSource* source = m_skins[i].m_source;
            if (source) {
                for (unsigned int j = 0; j < source->m_childCount; j++) {
                    CUnkCarriedList* child = source->m_children[j];
                    if (child) {
                        Unk0x0048e800(child, reinterpret_cast<CUnkCarrier*>(m_skins[i].m_shape.m_object));
                    }
                }
            }
            else {
                CUnkPropertyB* colouring = new CUnkPropertyB;
                colouring->m_unk0x18 = 1;
                colouring->m_unk0x1c = 0;
                m_skins[i].Shape()->AddProperty(colouring);
            }
            CUnkPropertyA* depth = new CUnkPropertyA;
            depth->SetBit(true, 0);
            depth->SetBit(false, 1);
            m_skins[i].Shape()->AddProperty(depth);
            m_node->Attach(m_skins[i].m_shape.m_object, false);
            reinterpret_cast<CUnkSceneNodeTimer*>(m_skins[i].m_shape.m_object)->Unk0x0056b1f0();
            reinterpret_cast<CUnkSceneNodeTimer*>(m_skins[i].m_shape.m_object)->Unk0x0056b5b0();
            m_node->Update(-1.0f, true);
            bool first = i == 0;
            m_skins[i].Shape()->Hide(!first);
            m_skins[i].m_shown = first;
        }
        else {
            if (i == 0) {
                Unk0x004edd20(m_skins[0].Shape()->m_mesh->m_places, m_path, p_view);
                m_skins[0].m_shown = true;
                m_skins[0].Shape()->Hide(false);
                CUnkBall ball = Unk0x004ed650(p_from, p_to);
                m_skins[0].Shape()->m_mesh->m_ball = ball;
            }
            else if (m_skins[i - 1].m_shown) {
                m_skins[i].m_elapsed += p_time;
                float interval = g_unk0x0060e420 / m_skins[i].m_frequency;
                if (m_skins[i].m_elapsed > interval) {
                    m_skins[i].m_elapsed -= interval;
                    memcpy(m_skins[i].Shape()->m_mesh->m_places, m_skins[i - 1].Shape()->m_mesh->m_places,
                        m_skins[i].Shape()->m_mesh->m_count * sizeof(CUnkVector3));
                    m_skins[i].m_shown = true;
                    m_skins[i].Shape()->Hide(false);
                    m_skins[i].Shape()->m_mesh->m_ball = m_skins[i - 1].Shape()->m_mesh->m_ball;
                }
            }
            m_skins[i].Shape()->m_mesh->m_changed = 0xffff;
            m_skins[i].Shape()->m_owner->Update(-1.0f, true);
        }
    }
}
