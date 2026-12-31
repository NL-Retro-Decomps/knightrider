// Taking the properties off the nodes below a node. DaviMemory is the game's name, the others are ours.

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"

// As in davi_array_adds.cpp: an object that counts its references itself.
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

struct CUnkPropertyLink {
    CDaviRCPtr<CUnkAddItemC> m_item; // 0x00
    CUnkPropertyLink* m_next;        // 0x04
};

// One function deeper than the loops, so that the destructor stays a call (see the end of the file).
inline void DeleteLink(CUnkPropertyLink* p_link)
{
    if (p_link) {
        DestroyItem(&p_link->m_item);
        DaviMemory::Get()->Free(p_link, sizeof(CUnkPropertyLink));
    }
}

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

struct CUnkPropertyList {
    void Clear()
    {
        while (m_head) {
            CUnkPropertyLink* next = m_head->m_next;
            CUnkPropertyLink* link = m_head;
            DeleteLink(link);
            m_head = next;
        }
        reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(0);
    }

    void* m_unk0x00;
    CUnkPropertyLink* m_head; // 0x04
};

class CUnkShapeData {
public:
    void Unk0x0057c660(unsigned short p_count, void* p_points, void* p_unk0, void* p_unk1, void* p_unk2);

    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    void* m_points; // 0x1c
    void* m_unk0x20;
    void* m_unk0x24; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

class CUnkStrippedShape;

// Only the place of the function in the table matters.
class CUnkShapeParent {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual CDaviRCPtr<CUnkAddItemC> Unk0xa0(CUnkStrippedShape* p_child);
};

class CUnkStrippedShape {
public:
    char m_unk0x00[0x18];
    CUnkShapeParent* m_parent; // 0x18
    char m_unk0x1c[0xbc - 0x1c];
    CUnkPropertyList m_properties; // 0xbc
    char m_unk0xc4[0xe8 - 0xc4];
    CUnkShapeData* m_data; // 0xe8
};

struct CUnkTwoFlags {
    bool m_first;
    bool m_second;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00506d80
void Unk0x00506d80(CUnkStrippedShape* p_shape, const bool* p_check, CUnkTwoFlags p_flags)
{
    if (!p_flags.m_second && !p_flags.m_first) {
        p_shape->m_parent->Unk0xa0(p_shape);
        return;
    }
    if (!*p_check || !p_flags.m_first) {
        p_shape->m_properties.Clear();
    }
    CUnkShapeData* data = p_shape->m_data;
    data->Unk0x0057c660(data->m_count, data->m_points, 0, data->m_unk0x24, 0);
    data->m_changed = 0xffff;
}

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065cd78; // leaf_methods_eleven.cpp
extern CUnkRtti g_unk0x0065cea0; // scene_collect.cpp
extern int g_unk0x0065cdb0;      // name_links.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkNiObject* CastTo(const void* p_rtti, CUnkNiObject* p_object)
{
    return p_object->IsKindOf(p_rtti) ? p_object : 0;
}

class CUnkGroupNode : public CUnkNiObject {
public:
    char m_unk0x04[0xbc - 0x04];
    CUnkPropertyList m_properties; // 0xbc
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkNiObject** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

class CUnkSubNode {
public:
    void Unk0x005824b0(); // node_property_swap.cpp
};

struct CUnkTextureNode;

bool Unk0x005025c0(void* p_unk); // sibling_shapes.cpp
bool Unk0x00513560(void* p_unk); // state_steps_and_releases.cpp
void Unk0x00506e60(CUnkTextureNode* p_node, const bool* p_check, CUnkTwoFlags p_flags); // texture_change_check.cpp

// FUNCTION: KNIGHTRIDER 0x00506c10
void Unk0x00506c10(int p_unk0, int p_unk1, CUnkTwoFlags p_flags)
{
    CUnkGroupNode* node = reinterpret_cast<CUnkGroupNode*>(p_unk0);
    if (Unk0x005025c0(node)) {
        p_flags.m_first = true;
    }
    if (Unk0x00513560(node)) {
        p_flags.m_second = true;
    }
    if (!*reinterpret_cast<const bool*>(p_unk1) || !p_flags.m_first) {
        node->m_properties.Clear();
        reinterpret_cast<CUnkSubNode*>(node)->Unk0x005824b0();
    }
    for (unsigned int i = 0; i < node->m_size; i++) {
        CUnkNiObject* child = node->m_children[i];
        if (!child) {
            continue;
        }
        if (CUnkNiObject* shape = CastTo(&g_unk0x0065cd78, child)) {
            Unk0x00506d80(reinterpret_cast<CUnkStrippedShape*>(shape), reinterpret_cast<const bool*>(p_unk1), p_flags);
        }
        else if (CUnkNiObject* textured = CastTo(&g_unk0x0065cea0, child)) {
            Unk0x00506e60(reinterpret_cast<CUnkTextureNode*>(textured), reinterpret_cast<const bool*>(p_unk1), p_flags);
        }
        else if (CUnkNiObject* group = CastTo(&g_unk0x0065cdb0, child)) {
            Unk0x00506c10(reinterpret_cast<int>(group), p_unk1, p_flags);
        }
    }
}

// The depth at the end of the file counts for the templates (docs/COMPILER.md).
#pragma inline_depth(2)
