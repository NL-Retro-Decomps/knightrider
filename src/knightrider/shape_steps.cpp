// Steps over the shapes of a scene. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkShapeType {
    const char* m_name;          // 0x00
    const CUnkShapeType* m_base; // 0x04
};

struct CUnkShapeColor {
    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkShapeData {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x24 - 0x0a];
    CUnkShapeColor* m_colors; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

class CUnkShapeNode {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkShapeType* GetType() const;

    bool IsType(const void* p_type) const
    {
        for (const CUnkShapeType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    void Unk0x005ace10(int p_unk);
    void Unk0x005acd30();

    char m_unk0x04[0xe4 - 0x04];
    CUnkShapeNode** m_children; // 0xe4
    union {
        CUnkShapeData* m_data; // 0xe8
        int m_unk0xe8;
    };
    unsigned int m_childCount; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d0b0; // the type of a shape made of strips

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005acd30
// CUnkShapeNode::Unk0x005acd30

void CUnkShapeNode::Unk0x005acd30()
{
}

// LIBRARY: KNIGHTRIDER 0x005ace10
// CUnkShapeNode::Unk0x005ace10

void CUnkShapeNode::Unk0x005ace10(int p_unk)
{
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x0065a894
int g_unk0x0065a894;

// Counts how many points go away.
// FUNCTION: KNIGHTRIDER 0x00489a90
void Unk0x00489a90(CUnkShapeNode* p_node, int p_unk)
{
    if (!p_node) {
        return;
    }
    if (p_node->IsType(&g_unk0x0065d0b0)) {
        unsigned short before = p_node->m_data->m_count;
        p_node->Unk0x005ace10(0);
        p_node->Unk0x005acd30();
        g_unk0x0065a894 += before - p_node->m_data->m_count;
    }
    if (p_node->IsType(&g_unk0x0065cdb0)) {
        for (unsigned int i = 0; i < p_node->m_childCount; i++) {
            CUnkShapeNode* child = p_node->m_children[i];
            if (child) {
                Unk0x00489a90(child, p_unk);
            }
        }
    }
}

class CUnkSceneObject : public CDaviRC {};

class CUnk0x0048d950 {
public:
    int Unk0x0048d950(); // trivial_methods.cpp
};

struct CUnkSpot {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkScaler {
public:
    int Unk0x0048d2e0(CDaviRCPtr<CUnkSceneObject> p_object); // constructors_with_steps.cpp
    void Unk0x0048d780(CUnkShapeNode* p_shape, int p_index);
    void Unk0x0048d890(CUnkShapeNode* p_shape);

    char m_unk0x00[0x18];
    CUnkSpot* m_colors; // 0x18
    char m_unk0x1c[0x24 - 0x1c];
    CUnkSpot* m_scales; // 0x24
    char m_unk0x28[0x34 - 0x28];
    bool m_unk0x34; // 0x34
    int m_changes;  // 0x38
};

#pragma auto_inline(off)
// Takes a colour out of every point again: one part is divided by that of the colour, and the other two become the same.
// FUNCTION: KNIGHTRIDER 0x0048d780
void CUnkScaler::Unk0x0048d780(CUnkShapeNode* p_shape, int p_index)
{
    CUnkShapeColor* colors = p_shape->m_data->m_colors;
    if (!colors) {
        return;
    }
    for (int i = 0; i < p_shape->m_data->m_count; i++) {
        if (colors[i].m_r > 0.0f && m_colors[p_index].m_x > 0.0f) {
            colors[i].m_g = colors[i].m_r = colors[i].m_r / m_colors[p_index].m_x;
            colors[i].m_b = colors[i].m_r;
        }
        else if (colors[i].m_g > 0.0f && m_colors[p_index].m_y > 0.0f) {
            colors[i].m_r = colors[i].m_g = colors[i].m_g / m_colors[p_index].m_y;
            colors[i].m_b = colors[i].m_g;
        }
        else if (colors[i].m_b > 0.0f && m_colors[p_index].m_z > 0.0f) {
            colors[i].m_r = colors[i].m_b = colors[i].m_b / m_colors[p_index].m_z;
            colors[i].m_g = colors[i].m_b;
        }
    }
    p_shape->m_data->m_changed |= 4;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0048d890
void CUnkScaler::Unk0x0048d890(CUnkShapeNode* p_shape)
{
    CUnkShapeColor* colors = p_shape->m_data->m_colors;
    if (!colors) {
        return;
    }
    int index = Unk0x0048d2e0(
        reinterpret_cast<CUnkSceneObject*>(reinterpret_cast<CUnk0x0048d950*>(p_shape)->Unk0x0048d950()));
    if (index != -1) {
        if (m_unk0x34) {
            Unk0x0048d780(p_shape, index);
        }
        for (int i = 0; i < p_shape->m_data->m_count; i++) {
            colors[i].m_r *= m_scales[index].m_x;
            colors[i].m_g *= m_scales[index].m_y;
            colors[i].m_b *= m_scales[index].m_z;
        }
        p_shape->m_data->m_changed |= 4;
        m_changes++;
    }
}
