// Changing the colours of a node and of everything below it. CDaviNiVertexPaintIterator and CDaviNiObjectIterator are
// the game's names (from the RTTI), the others are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "vertex_paint_iterator.h"

struct CUnkSelfDeleting;

// Only what is called here (leaf_methods_three.cpp).
template <>
class DaviArray<CDaviRCPtr<CUnkSelfDeleting> > {
public:
    void Clear(bool p_free); // 0x004c5970
};

inline CUnkFoundObjects::~CUnkFoundObjects()
{
    reinterpret_cast<DaviArray<CDaviRCPtr<CUnkSelfDeleting> >*>(this)->Clear(true);
}

inline CUnkPreviousScaleRow::~CUnkPreviousScaleRow()
{
    operator delete(m_items);
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}

inline CUnkScaleRow::~CUnkScaleRow()
{
    operator delete(m_items);
    m_capacity = 0;
    m_count = 0;
    m_items = 0;
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkPaintedType {
    const char* m_name;            // 0x00
    const CUnkPaintedType* m_base; // 0x04
};

// An object of the engine: counted, and the release leaves the count alone before the delete.
class CUnkPaintedObject {
public:
    virtual ~CUnkPaintedObject();
    virtual const CUnkPaintedType* GetType() const; // vtable+0x04

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkPaintedType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    unsigned int m_refs; // 0x04
};

// The nested choices make the compiler test the result again, as the original does.
inline CUnkPaintedObject* Cast(const void* p_type, CUnkPaintedObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    CUnkPaintedObject* object = reinterpret_cast<CUnkPaintedObject*>(m_object);
    if (object) {
        object->Release();
    }
}

// Turns the colours of a node and of everything below it into greys, and gives how many objects were changed.
// FUNCTION: KNIGHTRIDER 0x0048d960
int Unk0x0048d960(CDaviRCPtr<NiNode> p_node, int p_kind, bool p_unk)
{
    CDaviNiVertexPaintIterator iterator(p_unk, CDaviNiVertexPaintIterator::Mode_Grey, p_kind);
    iterator.Unk0x00489910(p_node.m_object);
    return iterator.m_changes;
}

extern int g_unk0x0065cea8; // the type of an object of a scene, of name_links.cpp
extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065cc48; // node_fading.cpp: the type of a material
class CUnkRtti;
extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp

struct CUnkPaintColour {
    CUnkPaintColour() {}
    CUnkPaintColour(float p_r, float p_g, float p_b) : m_r(p_r), m_g(p_g), m_b(p_b) {}

    float m_r;
    float m_g;
    float m_b;
};

class CUnkPaintedMaterial : public CUnkPaintedObject {
public:
    const CUnkPaintColour& Colour() const { return m_colour; }
    void SetColour(const CUnkPaintColour& p_colour)
    {
        m_colour = p_colour;
        m_changes++;
    }

    char m_unk0x08[0x28 - 0x08];
    CUnkPaintColour m_colour; // 0x28
    char m_unk0x34[0x54 - 0x34];
    int m_changes; // 0x54
};

struct CUnkVertexColour {
    float Average() const { return (m_r + m_g + m_b) * (1.0f / 3.0f); }
    void SetAll(float p_value)
    {
        m_r = p_value;
        m_g = p_value;
        m_b = p_value;
    }

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkPaintedData {
    char m_unk0x00[0x08];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x24 - 0x0a];
    CUnkVertexColour* m_colours; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_changed; // 0x2e
};

class CUnkPlainCounted;

class CUnkCarriedSet {
public:
    void Unk0x0048fc80(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: takes one out

    void* m_item;
    void* m_next;
};

class CUnkPaintedNode : public CUnkPaintedObject {
public:
    char m_unk0x08[0x18 - 0x08];
    CUnkPaintedNode* m_parent; // 0x18
    char m_unk0x1c[0xbc - 0x1c];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc4[0xe8 - 0xc4];
    CUnkPaintedData* m_data; // 0xe8: of a shape
};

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

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

class CUnk0x0048d760 {
public:
    void Unk0x0048d760(CUnkPlainCounted* p_value); // passing_on_values.cpp: puts a property in
};

struct CUnkScaled;
class CUnkSceneObject;
class CUnkShapeNode;

class CUnkScaler {
public:
    void Unk0x0048d460(CUnkScaled* p_target, CUnkSceneObject* p_object); // constructors_with_steps.cpp
    void Unk0x0048d890(CUnkShapeNode* p_shape);                          // shape_steps.cpp
};

// The function with a pointer whose constructor is a call (0x00490050), as in effect_fade_steps.cpp.
typedef void (CUnkCarriedSet::*CUnkTakeOut)(CDaviRCPtr<NiNode> p_value);

// Changes the material of a node, or the colours of the vertices of a shape. A material with more than one holder is
// copied first.
// FUNCTION: KNIGHTRIDER 0x0048d500
void CDaviNiVertexPaintIterator::Unk0x00(CUnkOwnCounted* p_node, int p_unk)
{
    if (m_kind == Kind_Materials) {
        CUnkPaintedNode* node
            = static_cast<CUnkPaintedNode*>(Cast(&g_unk0x0065cea8, reinterpret_cast<CUnkPaintedObject*>(p_node)));
        if (node) {
            CUnkPaintedMaterial* material = static_cast<CUnkPaintedMaterial*>(Cast(&g_unk0x0065cc48,
                reinterpret_cast<CUnkPaintedObject*>(reinterpret_cast<CUnkWalkThing*>(node)->Unk0x0056ae80(3))));
            if (material) {
                if (material->m_refs > 1) {
                    CUnkPaintedMaterial* copy = reinterpret_cast<CUnkPaintedMaterial*>(
                        reinterpret_cast<CUnkLoadSource*>(material)->Unk0x0058be40());
                    CUnkTakeOut take = reinterpret_cast<CUnkTakeOut>(&CUnkCarriedSet::Unk0x0048fc80);
                    (node->m_properties.*take)(reinterpret_cast<NiNode*>(material));
                    reinterpret_cast<CUnk0x0048d760*>(node)->Unk0x0048d760(reinterpret_cast<CUnkPlainCounted*>(copy));
                    reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b1f0();
                    material = copy;
                }
                switch (m_mode) {
                case Mode_Grey: {
                    CUnkPaintColour colour = material->Colour();
                    float grey = (colour.m_r + colour.m_g + colour.m_b) * (1.0f / 3.0f);
                    colour.m_r = grey;
                    colour.m_g = grey;
                    colour.m_b = grey;
                    material->SetColour(colour);
                    m_changes++;
                    break;
                }
                case Mode_Scaled: {
                    CUnkPaintedObject* target = Cast(&g_unk0x0065cdb0, node);
                    if (!target) {
                        target = node->m_parent;
                    }
                    reinterpret_cast<CUnkScaler*>(this)->Unk0x0048d460(
                        reinterpret_cast<CUnkScaled*>(material), reinterpret_cast<CUnkSceneObject*>(target));
                    break;
                }
                }
            }
        }
    }
    else if (m_kind == Kind_Vertices) {
        switch (m_mode) {
        case Mode_Grey: {
            CUnkPaintedNode* shape = reinterpret_cast<CUnkPaintedNode*>(p_node);
            if (shape && shape->IsKindOf(&g_unk0x0065cd78)) {
                CUnkVertexColour* colours = shape->m_data->m_colours;
                if (colours) {
                    for (int i = 0; i < shape->m_data->m_count; i++) {
                        CUnkVertexColour* vertex = colours + i;
                        vertex->SetAll(vertex->Average());
                    }
                    shape->m_data->m_changed |= 4;
                    m_changes++;
                }
            }
            break;
        }
        case Mode_Scaled: {
            CUnkPaintedNode* shape = reinterpret_cast<CUnkPaintedNode*>(p_node);
            if (shape && shape->IsKindOf(&g_unk0x0065cd78)) {
                reinterpret_cast<CUnkScaler*>(this)->Unk0x0048d890(reinterpret_cast<CUnkShapeNode*>(shape));
            }
            break;
        }
        }
    }
}
