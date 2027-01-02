// How a generated text finds the shape it is put on. The names are ours. CUnkTextNode is LIKELY the game's
// CDaviMenuTextGenerator: menu_carousel_stepping.cpp calls this function on a member of that class.

#include "davi_rc_ptr.h"

#include <math.h>

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: one pointer less
};

// An object of the engine that counts its holders; its release does not mark the count.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    virtual const CUnkNiType* GetType() const; // vtable+0x04

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }
    // The same as Release, put in place.
    void Drop()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
};

static inline float LengthOf(float p_x, float p_y, float p_z)
{
    return (float) sqrt(p_x * p_x + p_y * p_y + p_z * p_z);
}

struct CUnkPoint3 {
    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float Length() const { return LengthOf(m_x, m_y, m_z); }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkShapeData {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08: the number of corners
    char m_unk0x0a[0x1c - 0x0a];
    CUnkPoint3* m_corners; // 0x1c
};

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // the engine's: the property of a kind
};

// A shape made of strips.
class CUnkTextShape : public CUnkPlainCounted {
public:
    CUnkPlainCounted* Property(int p_kind)
    {
        return reinterpret_cast<CUnkPlainCounted*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x08[0xe8 - 0x08];
    CUnkShapeData* m_data; // 0xe8
};

// The node of a scene, seen as a group.
class CDaviGameState {
public:
    char m_unk0x00[0xe4];
    CUnkPlainCounted** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: holds it

    CUnkPlain* m_object;
};

class CLeaf0x004023f0 {
public:
    float Unk0x004023f0(); // leaf_getters_100c.cpp: the length
};

extern int g_unk0x0065d0b0; // the type of a shape made of strips, of kind_and_state_steps.cpp

class CUnkTextNode {
public:
    void Unk0x004a3f20(CDaviGameState* p_node);

    char m_unk0x00[0x51];
    bool m_unk0x51;                          // 0x51
    bool m_unk0x52;                          // 0x52
    bool m_unk0x53;                          // 0x53
    CUnkPoint3 m_across;                     // 0x54: the direction of one side
    CUnkPoint3 m_down;                       // 0x60: the direction of the other
    CDaviRCPtr<CUnkTextShape> m_shape;       // 0x6c
    float m_height;                          // 0x70: the length of m_down before it is made one
    float m_width;                           // 0x74: the same of m_across
    int m_unk0x78;                           // 0x78
    CUnkPoint3 m_corner;                     // 0x7c: the corner where both sides begin
    char m_unk0x88[0x90 - 0x88];
    CDaviRCPtr<CUnkPlainCounted> m_property; // 0x90: of kind 0
    CUnk0x00517f80 m_otherProperty;          // 0x94: of kind 3
};

// The nested choices make the compiler test the result again, as the original does.
static inline CUnkPlainCounted* CastByCall(const void* p_type, CUnkPlainCounted* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                           static_cast<const CUnkWalked*>(p_type))
                           ? p_object
                           : 0)
                    : 0;
}

// Makes the length one, or makes it zero.
static inline void Normalize(CUnkPoint3& p_vector)
{
    float length = reinterpret_cast<CLeaf0x004023f0*>(&p_vector)->Unk0x004023f0();
    if (length > 0.000001f) {
        float scale = 1.0f / length;
        p_vector.m_x *= scale;
        p_vector.m_y *= scale;
        p_vector.m_z *= scale;
    }
    else {
        p_vector.m_x = 0.0f;
        p_vector.m_y = 0.0f;
        p_vector.m_z = 0.0f;
    }
}

// Takes the first child of the node that is a shape made of strips. Only one with four corners will do: its two sides
// give the directions and the size of the text, and its properties are kept.
// FUNCTION: KNIGHTRIDER 0x004a3f20
void CUnkTextNode::Unk0x004a3f20(CDaviGameState* p_node)
{
    m_shape = 0;
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkPlainCounted* child = p_node->m_children[i];
        if (child && child->IsKindOf(&g_unk0x0065d0b0)) {
            m_shape = static_cast<CUnkTextShape*>(CastByCall(&g_unk0x0065d0b0, child));
            break;
        }
    }
    if (m_shape.Get()) {
        CUnkShapeData* data = m_shape->m_data;
        if (data->m_count != 4) {
            CDaviRCPtr<CUnkTextShape>* kept = &m_shape;
            if (kept->Get()) {
                (*kept)->Drop();
            }
            kept->Clear();
            return;
        }
        CUnkPoint3* corners = data->m_corners;
        m_across = corners[2] - corners[3];
        m_down = corners[0] - corners[3];
        m_corner = corners[3];
        m_width = m_across.Length();
        m_height = m_down.Length();
        Normalize(m_across);
        Normalize(m_down);
        m_property = m_shape->Property(0);
        m_otherProperty.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(m_shape->Property(3)));
        m_unk0x52 = true;
        m_unk0x51 = true;
        m_unk0x53 = true;
    }
}
