// Appends to lists of records and of scene objects. The names are ours.

#include <new.h>

// As DaviArray, with everything put in place.
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkRecord12 {
    int m_unk0x00[3];
};

struct CUnkRecord16 {
    int m_unk0x00[4];
};

class CUnkRecords12 {
public:
    void Unk0x004c58a0(const CUnkRecord12& p_record);

    CUnkGrownRow<CUnkRecord12> m_row; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004c58a0
void CUnkRecords12::Unk0x004c58a0(const CUnkRecord12& p_record)
{
    m_row.Add(p_record);
}

class CUnkRecords16 {
public:
    void Unk0x004901a0(const CUnkRecord16& p_record);

    CUnkGrownRow<CUnkRecord16> m_row; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004901a0
void CUnkRecords16::Unk0x004901a0(const CUnkRecord16& p_record)
{
    m_row.Add(p_record);
}

class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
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

    CUnkSceneObject* m_object; // 0x00
};

CUnkSceneRef* MoveRefs(CUnkSceneRef* p_from, CUnkSceneRef* p_end, CUnkSceneRef* p_to); // scene_collect.cpp

struct CUnkSceneRefList {
    __forceinline void Add(const CUnkSceneRef& p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkSceneRef* items = (CUnkSceneRef*) operator new(capacity * sizeof(CUnkSceneRef));
            MoveRefs(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkSceneRef(p_ref);
        m_count++;
    }

    CUnkSceneRef* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

struct CUnkEffectLink {
    CUnkSceneObject* m_effect;
    CUnkEffectLink* m_next; // 0x04
};

struct CUnkEffectOwner {
    char m_unk0x00[0xf8];
    CUnkEffectLink m_effects; // 0xf8
};

// Appends every effect of the chain to the list.
// FUNCTION: KNIGHTRIDER 0x00502190
void Unk0x00502190(CUnkEffectOwner* p_owner, CUnkSceneRefList& p_list)
{
    for (CUnkEffectLink* link = &p_owner->m_effects; link; link = link->m_next) {
        CUnkSceneRef effect(link->m_effect);
        if (effect.m_object) {
            p_list.Add(effect);
        }
    }
}
