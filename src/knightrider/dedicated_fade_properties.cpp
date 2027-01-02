// Readying the node of a dedicated object for fading. NiNode is the game's name (from its RTTI), the others are ours.
// The declarations are those of effect_fade_steps.cpp, which has the same function for effects; CUnkDedicatedNode is its
// CUnkFadedNode.

#include "davi_memory.h"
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

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();

    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

// As in particle_blend_properties.cpp, which explains the two factors and has the table.
enum BlendFactor {
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(BlendFactor_SourceAlpha, 0xf, 1);
        SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // For the destructor that the linker may take from this file: see particle_blend_properties.cpp.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void SetBlending() { m_flags |= 1; }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkBackColour {
    float m_values[3];
};

extern CUnkTriple3 g_unk0x0065cff8;    // corona_construction.cpp
extern CUnkBackColour g_unk0x0065c9e0; // ni_application_start.cpp

// LIKELY how a node reflects light, and how see-through it is: 0x004f00b0 gives one (type 0x0065cc48) four colours,
// and the value at 0x50 is what fades.
class CUnkFadeProperty {
public:
    CUnkFadeProperty(); // node_fading.cpp
    virtual ~CUnkFadeProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetFirst(const CUnkTriple3& p_colour)
    {
        m_first = p_colour;
        m_changes++;
    }
    void SetSecond(const CUnkTriple3& p_colour)
    {
        m_second = p_colour;
        m_changes++;
    }
    void SetThird(const CUnkTriple3& p_colour)
    {
        m_third = p_colour;
        m_changes++;
    }
    void SetFourth(const CUnkTriple3& p_colour)
    {
        m_fourth = p_colour;
        m_changes++;
    }
    void SetUnk0x4c(float p_value)
    {
        m_unk0x4c = p_value;
        m_changes++;
    }
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x1c - 0x08];
    CUnkTriple3 m_first;  // 0x1c
    CUnkTriple3 m_second; // 0x28
    CUnkTriple3 m_third;  // 0x34
    CUnkTriple3 m_fourth; // 0x40
    float m_unk0x4c;      // 0x4c
    float m_value;        // 0x50
    int m_changes;        // 0x54
    int m_unk0x58;
};

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value); // carried_removal.cpp: takes one out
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

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

// As in leaf_methods_three.cpp.
class CUnkPitched {
public:
    void Unk0x00529a30();
    CUnkDedicatedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode; // 0x94
    char m_unk0x95[3];
    CUnkDedicatedNode* m_node; // 0x98
    char m_unk0x9c[0x11f - 0x9c];
    bool m_ready; // 0x11f: whether the node can fade
};

// The same as 0x004f00b0 (effect_fade_steps.cpp): readies the node for fading, once.
// FUNCTION: KNIGHTRIDER 0x00529a30
void CUnkPitched::Unk0x00529a30()
{
    if (m_ready) {
        return;
    }
    m_ready = true;
    CUnkDedicatedNode* node = Node();
    if (node) {
        CUnkPlainCounted* old = node->Property(0);
        if (old) {
            node->m_properties.Unk0x0048fc80(old);
        }
        NiAlphaProperty* blending = new NiAlphaProperty;
        blending->SetSource(BlendFactor_SourceAlpha);
        blending->SetTarget(BlendFactor_InverseSourceAlpha);
        blending->SetBit(true, 0);
        node->m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(blending));
        if (!Unk0x00529c20(node)) {
            CUnkFadeProperty* light = new CUnkFadeProperty;
            light->SetFirst(g_unk0x0065cff8);
            light->SetSecond(g_unk0x0065cff8);
            light->SetThird(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c9e0));
            light->SetFourth(reinterpret_cast<const CUnkTriple3&>(g_unk0x0065c9e0));
            light->SetUnk0x4c(10.0f);
            light->SetValue(1.0f);
            node->m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(light));
        }
        reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b1f0();
    }
}
