// Changes something in a node of a scene and all below it. CDaviNiObjectIterator and CDaviNiEffectChanger are the
// game's names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

struct CUnkShapeData {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08
};

class CUnkShapeNode {
public:
    virtual ~CUnkShapeNode();

    bool IsType(const void* p_type)
    {
        return reinterpret_cast<CUnkWalker*>(this)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_type));
    }
    void Unk0x005ace10(int p_unk);
    void Unk0x005acd30();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkShapeNode** m_children; // 0xe4
    CUnkShapeData* m_data;      // 0xe8
    unsigned int m_childCount;  // 0xec
};

struct CUnkShapePointer {
    ~CUnkShapePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkShapeNode* m_object;
};

// As in davi_array_adds.cpp.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

typedef CDaviRCPtr<CUnkAddItemC> CUnkFoundPart;

// The steps are LIKELY: with these the compiler calls the deleting destructor of a part as the original does.
inline void EndPart(CUnkFoundPart* p_part) { p_part->~CDaviRCPtr<CUnkAddItemC>(); }
inline void EndPartDeep(CUnkFoundPart* p_part) { EndPart(p_part); }

template <>
inline void DestroyItems(CUnkFoundPart* p_from, CUnkFoundPart* p_end)
{
    for (; p_from != p_end; p_from++) {
        EndPartDeep(p_from);
    }
}

struct CUnkFoundRow {
    CUnkFoundRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundRow() { DropAll(); }

    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkFoundPart* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CUnkOwnCounted;

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator() {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node); // node_iterators.cpp

    CUnkFoundRow m_found; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00610ee0
class CDaviNiEffectChanger : public CDaviNiObjectIterator {
public:
    CDaviNiEffectChanger(bool p_unk0x10, int p_kind) : m_unk0x10(p_unk0x10), m_changed(0), m_kind(p_kind) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10; // 0x10
    int m_changed;  // 0x14
    int m_kind;     // 0x18
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d0b0; // the type of a shape made of strips
extern int g_unk0x0065a894; // shape_steps.cpp

void Unk0x00489a90(CUnkShapeNode* p_node, int p_unk); // shape_steps.cpp

// The first step of 0x00489a90, put in place here.
static __forceinline void DropPoints(CUnkShapeNode* p_node, bool p_unk)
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
                reinterpret_cast<void (*)(CUnkShapeNode*, bool)>(Unk0x00489a90)(child, p_unk);
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00489d50
int Unk0x00489d50(CUnkShapePointer p_node, int p_kind, bool p_unk)
{
    CDaviNiEffectChanger changer(p_unk, p_kind);
    g_unk0x0065a894 = 0;
    switch (p_kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        changer.CDaviNiObjectIterator::Unk0x00489910(p_node.m_object);
        break;
    case 6:
        DropPoints(p_node.m_object, p_unk);
        break;
    }
    return changer.m_changed;
}
