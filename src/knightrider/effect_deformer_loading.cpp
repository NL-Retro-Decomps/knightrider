// Taking hold of the shapes that an effect deforms. CEffectDeformer is the game's name (from its RTTI), the others
// are ours.

#include "davi_array.h"

class CDaviGameState;
class CDaviIniFile;

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp

struct CUnkPoint3 {
    CUnkPoint3() {}

    float x;
    float y;
    float z;
};

struct CUnkDeformedMesh {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    CUnkPoint3* m_points; // 0x1c
};

// An object of the engine's tree that counts its holders.
class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

inline CUnkSceneObject* CastTo(const CUnkRtti* p_rtti, CUnkSceneObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkSceneGroup : public CUnkSceneObject {
public:
    char m_unk0x08[0xe4 - 0x08];
    CUnkSceneObject** m_children; // 0xe4
    char m_unk0xe8[0xf0 - 0xe8];
    int m_used; // 0xf0: how many slots are filled
};

class CUnkSceneShape : public CUnkSceneObject {
public:
    char m_unk0x08[0xe8 - 0x08];
    CUnkDeformedMesh* m_mesh; // 0xe8
};

// A counted pointer to such an object.
class CUnkSceneRef {
public:
    CUnkSceneRef(CUnkSceneObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkSceneRef(const CUnkSceneRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSceneRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(CUnkSceneObject* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkSceneObject* m_object; // 0x00
};

CUnkSceneRef* MoveRefs(CUnkSceneRef* p_from, CUnkSceneRef* p_end, CUnkSceneRef* p_to); // scene_collect.cpp

inline void MoveRefs(CUnkPoint3** p_from, CUnkPoint3** p_end, CUnkPoint3** p_to)
{
    for (; p_from != p_end; p_from++, p_to++) {
        new (p_to) CUnkPoint3*(*p_from);
    }
}

template <class T>
class CUnkDeformerRow {
public:
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            MoveRefs(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CEffectDeformer {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c();
    virtual void V50(CDaviGameState* p_state, CDaviIniFile* p_file);

    void Unk0x004ef560(CDaviGameState* p_state, CDaviIniFile* p_file);

    char m_unk0x04[0xd4 - 0x04];
    CUnkPoint3 m_low;                      // 0xd4
    CUnkPoint3 m_high;                     // 0xe0
    CUnkSceneRef m_group;                  // 0xec
    CUnkDeformerRow<CUnkSceneRef> m_parts; // 0xf0
    CUnkDeformerRow<CUnkPoint3*> m_forms;  // 0xfc: the points of each part before they are deformed
};

inline float Value(const float& p_value) { return p_value; }

inline float Smaller(const float& p_a, const float& p_b)
{
    return Value(p_a) < Value(p_b) ? p_a : p_b;
}

inline float Larger(const float& p_a, const float& p_b)
{
    return Value(p_a) > Value(p_b) ? p_a : p_b;
}

// Does not match yet: at the end of the loop over the points, m_high.z is stored two instructions earlier than in the
// original. The form of the comparisons (Value) and of MoveRefs was found by searching.
// Keeps every shape in the group and a copy of its points, and finds the box around all of them. The loop runs to the
// number of filled slots (0xf0), not to the size of the array (0xec): with an empty slot in between, the last children
// are left out. So it is in the original (0x004ef5a4).
// FUNCTION: KNIGHTRIDER 0x004ef560
void CEffectDeformer::Unk0x004ef560(CDaviGameState* p_state, CDaviIniFile* p_file)
{
    bool first = true;
    m_group = reinterpret_cast<CUnkSceneObject*>(p_state);
    if (m_group.m_object) {
        int used = static_cast<CUnkSceneGroup*>(m_group.m_object)->m_used;
        for (int i = 0; i < used; i++) {
            CUnkSceneShape* shape = static_cast<CUnkSceneShape*>(
                CastTo(&g_unk0x0065cd78, static_cast<CUnkSceneGroup*>(m_group.m_object)->m_children[i]));
            if (shape) {
                int count = shape->m_mesh->m_count;
                CUnkPoint3* points = shape->m_mesh->m_points;
                if (count > 0) {
                    if (first) {
                        first = false;
                        m_high = points[0];
                        m_low = points[0];
                    }
                    CUnkPoint3* form = new CUnkPoint3[count];
                    for (int j = 0; j < count; j++) {
                        form[j] = points[j];
                        m_low.x = Smaller(points[j].x, m_low.x);
                        m_low.y = Smaller(points[j].y, m_low.y);
                        m_low.z = Smaller(points[j].z, m_low.z);
                        m_high.x = Larger(points[j].x, m_high.x);
                        m_high.y = Larger(points[j].y, m_high.y);
                        m_high.z = Larger(points[j].z, m_high.z);
                    }
                    m_parts.Add(CUnkSceneRef(shape));
                    m_forms.Add(form);
                }
            }
        }
    }
    V50(p_state, p_file);
}
