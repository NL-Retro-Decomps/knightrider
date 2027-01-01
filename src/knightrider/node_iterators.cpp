// Objects that go through a node of a scene and all below it. CDaviNiObjectIterator, CDaviShadowSkinIterator and
// CDaviRaceChunkSystemIteratorStaticGeom and
// CDaviNiObjectIteratorRemoveGraphics are the game's names (from its RTTI), the others are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "davi_array.h"
#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

// Many files call this one.
// TEMPLATE: KNIGHTRIDER 0x00403d90
// CUnkOwnCounted::Unk0x00403d90

struct CUnkFoundPart {
    ~CUnkFoundPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

// The steps are LIKELY: with this many, the compiler stops putting the calls in place where the original does.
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

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator() {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node);

    CUnkFoundRow m_found; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0060e5e0
// class CDaviNiObjectIterator

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00489910
void CDaviNiObjectIterator::Unk0x00489910(void* p_node)
{
}
#pragma auto_inline(on)

// Shared with the other iterators.
// SYNTHETIC: KNIGHTRIDER 0x004c0280
// CDaviNiObjectIterator::`scalar deleting destructor'

class CUnkCountedNode {
public:
    virtual ~CUnkCountedNode();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The counted pointer to a node, as a parameter: here the function that gets it releases it.
inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    CUnkCountedNode* object = reinterpret_cast<CUnkCountedNode*>(m_object);
    if (object) {
        object->Release();
    }
}

class CShadowSkin;

// VTABLE: KNIGHTRIDER 0x00612c48
class CDaviShadowSkinIterator : public CDaviNiObjectIterator {
public:
    CDaviShadowSkinIterator(bool p_unk0x10, CShadowSkin* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10;    // 0x10
    CShadowSkin* m_target; // 0x14
    int m_unk0x18;     // 0x18
};

// Goes through a node and what is below it for a shadow.
// FUNCTION: KNIGHTRIDER 0x004b3000
void Unk0x004b3000(CDaviRCPtr<NiNode> p_node, CShadowSkin* p_target, int p_unk0, bool p_unk1)
{
    CDaviShadowSkinIterator iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

class CUnkChunkSystem;

// VTABLE: KNIGHTRIDER 0x00612a88
class CDaviRaceChunkSystemIteratorStaticGeom : public CDaviNiObjectIterator {
public:
    CDaviRaceChunkSystemIteratorStaticGeom(bool p_unk0x10, CUnkChunkSystem* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);
    void Unk0x004affb0(class CUnkIteratedNode* p_node, int p_unk);

    bool m_unk0x10;    // 0x10
    CUnkChunkSystem* m_target; // 0x14
    int m_unk0x18;     // 0x18
};

// The same for the pieces of a track.
// FUNCTION: KNIGHTRIDER 0x004aff00
void Unk0x004aff00(CDaviRCPtr<NiNode> p_node, CUnkChunkSystem* p_target, int p_unk0, bool p_unk1)
{
    CDaviRaceChunkSystemIteratorStaticGeom iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkIteratedType {
    const char* m_name;             // 0x00
    const CUnkIteratedType* m_base; // 0x04
};

class CUnkIteratedNode {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkIteratedType* GetType() const;

    bool IsType(const void* p_type) const
    {
        for (const CUnkIteratedType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            Delete(1);
        }
    }

    int m_refs; // 0x04
};

struct CUnkNodeHolder {
    CUnkNodeHolder(CUnkIteratedNode* p_node) : m_node(p_node) { m_node->AddRef(); }
    ~CUnkNodeHolder() { m_node->Release(); }

    CUnkIteratedNode* m_node; // 0x00
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
class CUnkRtti;
extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings file
};

// GLOBAL: KNIGHTRIDER 0x0065ab21
bool g_unk0x0065ab21;

// GLOBAL: KNIGHTRIDER 0x0063a7c8
bool g_unk0x0063a7c8 = true;

// Whether pieces of an unknown kind are skipped, as the settings file says.
inline bool IgnoreUnknownChunks()
{
    if (!g_unk0x0065ab21) {
        g_unk0x0065ab21 = true;
        g_unk0x0063a7c8 = reinterpret_cast<IniSection*>(
            reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0()->Unk0x004dc210("ChunkSystem"))
                              ->GetBoolOrAdd("IgoreUnknownChunks", g_unk0x0063a7c8);
    }
    return g_unk0x0063a7c8;
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004affb0
void CDaviRaceChunkSystemIteratorStaticGeom::Unk0x004affb0(CUnkIteratedNode* p_node, int p_unk)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004b03d0
void CDaviRaceChunkSystemIteratorStaticGeom::Unk0x00(CUnkOwnCounted* p_node, int p_unk)
{
    CUnkIteratedNode* node = reinterpret_cast<CUnkIteratedNode*>(p_node);
    if (node && node->IsType(&g_unk0x0065cdb0)) {
        CUnkNodeHolder group(node);
        Unk0x004affb0(node, p_unk);
    }
    else if (node && node->IsType(&g_unk0x0065cd78)) {
        if (IgnoreUnknownChunks()) {
            node->AddRef();
            node->Release();
        }
    }
}

// VTABLE: KNIGHTRIDER 0x0060e5f0
class CUnkCountIterator : public CDaviNiObjectIterator {
public:
    CUnkCountIterator(bool p_unk0x10, int p_unk0x14) : m_unk0x10(p_unk0x10), m_unk0x14(p_unk0x14), m_result(0) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10; // 0x10
    int m_unk0x14;  // 0x14
    int m_result;   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00406c00
int Unk0x00406c00(CDaviRCPtr<NiNode> p_node, int p_unk0, bool p_unk1)
{
    CUnkCountIterator iterator(p_unk1, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
    return iterator.m_result;
}

class CDaviGameState : public CUnkCountedNode {};

struct CUnkTakenShapes {
    void* m_items; // 0x00
    int m_count;   // 0x04
};

// Takes the shapes it comes across. Its function is in list_takes_and_removes.cpp.
// VTABLE: KNIGHTRIDER 0x006152fc
class CUnkShapeIterator : public CDaviNiObjectIterator {
public:
    CUnkShapeIterator(int p_unk0x14, CUnkTakenShapes* p_shapes) : m_unk0x14(p_unk0x14), m_shapes(p_shapes), m_unk0x1c(0)
    {
        m_unk0x10 = false;
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10;            // 0x10
    int m_unk0x14;             // 0x14
    CUnkTakenShapes* m_shapes; // 0x18
    int m_unk0x1c;             // 0x1c
};

// Gives the number of shapes after the ones of this node have been added.
// FUNCTION: KNIGHTRIDER 0x005136e0
int Unk0x005136e0(int p_unk0, CDaviRCPtr<CDaviGameState> p_node, int p_unk1, int p_unk2)
{
    CUnkTakenShapes* shapes = reinterpret_cast<CUnkTakenShapes*>(p_unk1);
    CUnkShapeIterator iterator(p_unk0, shapes);
    iterator.Unk0x00489910(p_node.Get());
    return iterator.m_shapes->m_count;
}

// GLOBAL: KNIGHTRIDER 0x0065ad55
bool g_unk0x0065ad55;
// GLOBAL: KNIGHTRIDER 0x0065ad56
bool g_unk0x0065ad56;
// GLOBAL: KNIGHTRIDER 0x0065ad57
bool g_unk0x0065ad57;
// GLOBAL: KNIGHTRIDER 0x0063b0bd
bool g_unk0x0063b0bd = true;

// A class in between without anything of its own, which the game's RTTI does not have. With it the destructors nest
// as deep as in the original.
class CUnkAskingBase : public CDaviNiObjectIterator {
public:
    ~CUnkAskingBase() {}
};

// VTABLE: KNIGHTRIDER 0x006133bc
class CDaviNiObjectIteratorRemoveGraphics : public CUnkAskingBase {
public:
    CDaviNiObjectIteratorRemoveGraphics(bool p_unk0x10) : m_unk0x10(p_unk0x10) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk); // node_iterator_remove_graphics.cpp

    bool m_unk0x10; // 0x10
};

// Asks something of a node and all below it. The answer is left in a global by the iterator.
// FUNCTION: KNIGHTRIDER 0x004c01a0
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk)
{
    if (g_unk0x0065ad55) {
        return false;
    }
    g_unk0x0065ad57 = p_unk;
    CDaviNiObjectIteratorRemoveGraphics iterator(false);
    g_unk0x0063b0bd = true;
    g_unk0x0065ad56 = false;
    iterator.Unk0x00489910(p_node.Get());
    return g_unk0x0065ad56;
}
