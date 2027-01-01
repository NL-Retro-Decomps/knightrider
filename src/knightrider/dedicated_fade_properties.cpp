// Readying the node of a dedicated object for fading. NiNode is the game's name (from its RTTI), the others are ours.
// The declarations are those of effect_fade_steps.cpp, which has the same function for effects; CUnkDedicatedNode is its
// CUnkFadedNode.

#include "davi_rc_ptr.h"

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

// An object of the engine that counts its holders; its release does not mark the count.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    virtual const CUnkNiType* GetType() const; // vtable+0x04

    void AddRef() { m_refs++; }
    void Release();
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    unsigned int m_refs; // 0x04
};

// The nested choices make the compiler test the result again, as the original does.
inline CUnkPlainCounted* Cast(const void* p_type, CUnkPlainCounted* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

inline CUnkPlainCounted* CastByCall(const void* p_type, CUnkPlainCounted* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                           static_cast<const CUnkWalked*>(p_type))
                           ? p_object
                           : 0)
                    : 0;
}

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: takes one out
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in

    void* m_item;
    void* m_next;
};

class NiNode;

// The linker kept one copy of equal constructors, under the name of this one.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp

    NiNode* m_object;
};

// The two functions of CUnkCarriedSet with a pointer whose constructor is a call. The form serves the match, as in
// 0x004f0660: for the property of kind 8 the original calls the constructor, for the kinds 9 and 3 it has it in place.
typedef void (CUnkCarriedSet::*TakeOrPut)(CDaviRCPtr<NiNode> p_value);

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // the engine's: the property of a kind
};

class CUnkFreedItem;

class CUnkLoadSource {
public:
    CUnkFreedItem* Unk0x0058be40(); // leaf_methods_three.cpp: a copy
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
class CUnkRtti;
extern CUnkRtti g_unk0x0065c948; // leaf_methods_three.cpp
extern int g_unk0x0065ccd8;      // address_getters.cpp
extern int g_unk0x0065cc48;      // node_fading.cpp: the type of the property that fades

struct CUnkModeProperty {
    char m_unk0x00[0x18];
    int m_mode;    // 0x18
    int m_unk0x1c; // 0x1c: of the kind 9 only
};

// A node, with what only a group has.
struct CUnkDedicatedNode {
    CUnkPlainCounted* Property(int p_kind)
    {
        return reinterpret_cast<CUnkPlainCounted*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkDedicatedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

inline CUnkPlainCounted* CopyOf(CUnkPlainCounted* p_object)
{
    return reinterpret_cast<CUnkPlainCounted*>(reinterpret_cast<CUnkLoadSource*>(p_object)->Unk0x0058be40());
}

// The same as 0x004f0660 (effect_fade_steps.cpp) with p_copy set: readies the properties of a node and of everything
// below it for fading, and gives whether any of these nodes has the property of kind 3, the one that fades. A property
// with more than one holder is copied first. Kind 9 is NiVertexColorProperty (CONFIRMED) and kind 8 LIKELY the texturing
// property: see effect_fade_steps.cpp at 0x004f0660 for what that rests on.
// FUNCTION: KNIGHTRIDER 0x00529c20
bool Unk0x00529c20(CUnkDedicatedNode* p_node)
{
    bool found = false;
    CUnkPlainCounted* property = p_node->Property(8);
    CUnkPlainCounted* kind = CastByCall(&g_unk0x0065c948, property);
    if (kind && reinterpret_cast<CUnkModeProperty*>(kind)->m_mode != 2) {
        if (kind->m_refs > 1) {
            kind = CopyOf(kind);
            TakeOrPut take = reinterpret_cast<TakeOrPut>(&CUnkCarriedSet::Unk0x0048fc80);
            TakeOrPut put = reinterpret_cast<TakeOrPut>(&CUnkCarriedSet::Unk0x0043b270);
            (p_node->m_properties.*take)(reinterpret_cast<NiNode*>(property));
            (p_node->m_properties.*put)(reinterpret_cast<NiNode*>(kind));
        }
        reinterpret_cast<CUnkModeProperty*>(kind)->m_mode = 2;
    }
    property = p_node->Property(9);
    kind = CastByCall(&g_unk0x0065ccd8, property);
    if (kind && (reinterpret_cast<CUnkModeProperty*>(kind)->m_mode != 1 ||
                    reinterpret_cast<CUnkModeProperty*>(kind)->m_unk0x1c != 1)) {
        if (kind->m_refs > 1) {
            kind = CopyOf(kind);
            p_node->m_properties.Unk0x0048fc80(property);
            p_node->m_properties.Unk0x0043b270(kind);
        }
        reinterpret_cast<CUnkModeProperty*>(kind)->m_mode = 1;
        reinterpret_cast<CUnkModeProperty*>(kind)->m_unk0x1c = 1;
    }
    property = p_node->Property(3);
    kind = Cast(&g_unk0x0065cc48, property);
    if (kind) {
        if (kind->m_refs > 1) {
            kind = CopyOf(kind);
            p_node->m_properties.Unk0x0048fc80(property);
            p_node->m_properties.Unk0x0043b270(kind);
        }
        found = true;
    }
    CUnkDedicatedNode* group = reinterpret_cast<CUnkDedicatedNode*>(
        Cast(&g_unk0x0065cdb0, reinterpret_cast<CUnkPlainCounted*>(p_node)));
    if (group) {
        for (unsigned int i = 0; i < group->m_size; i++) {
            CUnkDedicatedNode* child = group->m_children[i];
            if (child && Unk0x00529c20(child)) {
                found = true;
            }
        }
    }
    return found;
}
