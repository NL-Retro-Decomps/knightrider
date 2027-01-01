// Pairs the shapes of a vehicle that morph: the shape it starts as, the one it becomes and the one that is shown.
// All names are ours, except CDaviRCPtr, DaviString and NiNode.

#include "davi_rc_ptr.h"
#include "davi_string.h"

class NiNode;

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// Counts its own references.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90(); // node_iterators.cpp: the release

    void AddRef() { m_refCount++; }
    __forceinline void Release() // the same, in place
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340), and it has the name of this class. What the
// pointers hold here is certainly not a CDaviGameState, but a NiNode.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    __forceinline CDaviRCPtr(NiNode* p_object) : m_object(reinterpret_cast<CUnkOwnCounted*>(p_object))
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    __forceinline ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

// So that its copy is a call of that one.
template <>
class CDaviRCPtr<NiNode> : public CDaviRCPtr<CDaviGameState> {
public:
    __forceinline CDaviRCPtr(NiNode* p_object) : CDaviRCPtr<CDaviGameState>(p_object) {}
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other) : CDaviRCPtr<CDaviGameState>(p_other) {}

    void operator=(const CDaviRCPtr<NiNode>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }
};

#include "vehicle_morph_part.h"

class CUnk0x00502af0 {
public:
    CUnk0x00502af0(); // leaf_methods_three.cpp

    char m_unk0x00[0x09];
    bool m_damageModel; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8; // name_table_lookups.cpp
CUnk0x00502af0* Unk0x0050a600();        // twin_copies.cpp: the same as Options

inline CUnk0x00502af0* Options()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another pointer and releases the old one
};

// The pointer of a part: its release is a call as a whole.
class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // target_settings.cpp

    void Put(CUnkPlain* p_value) { reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(p_value); }

    void operator=(const CDaviRCPtr<NiNode>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }
    // The same, with the release in place.
    void Take(const CDaviRCPtr<NiNode>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CUnkOwnCounted* m_object; // 0x00
};

class CUnkPaired {
public:
    int Unk0x00511f70();  // lookups_and_marks.cpp: whether the shapes go together
    bool Unk0x00511fa0(); // shape_point_compare.cpp
};

class CUnkColourChoice {
public:
    void Unk0x00511c70(int p_count); // string_holders.cpp: takes the colour that the settings name
};

class CUnk0x00511a50 {
public:
    CUnk0x00511a50(); // leaf_constructors_sounds.cpp
    ~CUnk0x00511a50()
    {
        m_from.Put(0);
        m_full.Put(0);
        m_shown.Put(0);
        m_unk0x28.Put(0);
    }

    bool m_unk0x00;
    int m_unk0x04;
    bool m_unk0x08;
    DaviString m_name;       // 0x0c
    CUnkHullPartPtr m_from;  // 0x10
    CUnkHullPartPtr m_full;  // 0x14
    CUnkHullPartPtr m_shown; // 0x18
    CUnkHullPartPtr m_unk0x1c;
    CUnkHullPartPtr m_unk0x20;
    CUnkHullPartPtr m_unk0x24;
    CUnkHullPartPtr m_unk0x28;
};

// The same record, as record_copies.cpp and seven_handles_reserve.cpp have it.
struct CUnkSevenHandles {
    CUnkSevenHandles(const CUnkSevenHandles& p_other);

    char m_unk0x00[0x2c];
};

class CLeaf0x00518480 {
public:
    int Unk0x00518480(int p_unk); // leaf_getters_100b.cpp: the next capacity
};

struct CUnkSelfDeleting;

template <class T>
class DaviArray {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray() { Clear(true); }

    void Clear(bool p_free);
    void Reserve(int p_capacity);

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkPartRow : public DaviArray<CUnkSevenHandles> {
public:
    void Add(const CUnkSevenHandles& p_part)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(reinterpret_cast<CLeaf0x00518480*>(this)->Unk0x00518480(m_count + 1));
        }
        new (m_items + m_count) CUnkSevenHandles(p_part);
        m_count++;
    }
};

typedef DaviArray<CDaviRCPtr<CUnkSelfDeleting> > CUnkShapeRow;

int Unk0x00513690(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_unk1); // file_stream_steps.cpp

class CUnkSortedEntries {
public:
    void Unk0x00513130(); // string_holders.cpp
};

// Takes the three models of the vehicle, and makes a part of every shape that has its like in the others. The second
// row stays empty in the original too. That one release is in place and the others are calls is as in the original.
// FUNCTION: KNIGHTRIDER 0x00512150
void CUnkRepeated::Unk0x00512150(CDaviRCPtr<NiNode> p_from, CDaviRCPtr<NiNode> p_full, CDaviRCPtr<NiNode> p_shown)
{
    CUnkShapeRow shapes;
    CUnkShapeRow unused;
    Unk0x0050a600();
    m_from = p_from;
    m_full = p_full;
    m_shown = p_shown;
    Unk0x00513690(m_from, reinterpret_cast<int>(&shapes), 1);
    for (int i = 0; i < shapes.m_count; i++) {
        CUnk0x00511a50 part;
        CDaviRCPtr<NiNode>* items = reinterpret_cast<CDaviRCPtr<NiNode>*>(shapes.m_items);
        if (items[i].m_object) {
            part.m_name = reinterpret_cast<const char*>(
                reinterpret_cast<CUnk0x004820c0*>(reinterpret_cast<NiNode*>(items[i].m_object)->m_parent)->Unk0x004820c0()
            );
        }
        part.m_from = reinterpret_cast<CDaviRCPtr<NiNode>*>(shapes.m_items)[i];
        if (Options()->m_damageModel) {
            part.m_full = Unk0x00512070(m_full, part.m_name);
        }
        part.m_shown.Take(Unk0x00512070(m_shown, part.m_name));
        part.m_unk0x28 = m_shown;
        if (static_cast<unsigned char>(reinterpret_cast<CUnkPaired&>(part).Unk0x00511f70())) {
            reinterpret_cast<CUnkColourChoice&>(part).Unk0x00511c70(m_scaleCount);
            reinterpret_cast<CUnkTextured&>(part).Unk0x00511a90();
            reinterpret_cast<CUnkPaired&>(part).Unk0x00511fa0();
            reinterpret_cast<CUnkPartRow&>(m_parts).Add(reinterpret_cast<const CUnkSevenHandles&>(part));
        }
    }
    Unk0x00512470(reinterpret_cast<NiNode*>(p_shown.m_object));
    reinterpret_cast<CUnkSortedEntries*>(this)->Unk0x00513130();
}
