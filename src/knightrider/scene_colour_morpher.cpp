// Changing the vertex colours of a scene and putting them back. DaviNiSceneColorMorpherData, its CGeomElement and
// CChunkColorList are the game's names (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "node_pointer.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aab0; // the type of a list of chunks, of name_links.cpp
extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp

struct CUnkQuad {
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

// An object of the engine, which counts its references itself.
class CUnkMorphedObject {
public:
    virtual ~CUnkMorphedObject();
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

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkColorKeys {
    virtual ~CUnkColorKeys();
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24(); virtual void V28();
    virtual void V2c();
    virtual unsigned short KeyCount() const; // vtable+0x30

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x24 - 0x08];
    CUnkQuad* m_keys; // 0x24
    char m_unk0x28[0x2e - 0x28];
    unsigned short m_flags; // 0x2e
};

struct CUnkReadColour;

class CUnkColourChange {
public:
    void Unk0x004abfd0(const CUnkReadColour* p_from, CUnkReadColour* p_to); // constructors_with_steps.cpp
};

class DaviNiSceneColorMorpherData {
public:
    class CGeomElement : public CDaviRC {
    public:
        CGeomElement(CDaviRCPtr<CUnkColorKeys> p_keys); // member_destructors_three.cpp

        void Morph(CUnkColourChange* p_change)
        {
            if (m_keys->m_keys) {
                for (int i = 0; i < m_keys->KeyCount(); i++) {
                    p_change->Unk0x004abfd0(
                        reinterpret_cast<const CUnkReadColour*>(&m_colors[i]),
                        reinterpret_cast<CUnkReadColour*>(&m_keys->m_keys[i])
                    );
                }
                m_keys->m_flags |= 4;
            }
        }
        void Restore()
        {
            if (m_keys->m_keys) {
                for (int i = 0; i < m_keys->KeyCount(); i++) {
                    m_keys->m_keys[i] = m_colors[i];
                }
                m_keys->m_flags |= 4;
            }
        }

        CDaviRCPtr<CUnkColorKeys> m_keys; // 0x08
        CUnkQuad* m_colors;               // 0x0c
        int m_unk0x10;
        int m_unk0x14;
    };
};

typedef DaviNiSceneColorMorpherData::CGeomElement CGeomElement;

class CChunkColorList {
public:
    CChunkColorList(); // member_constructors2.cpp

    char m_unk0x00[0x14];
};

class CUnkPackedColours {
public:
    void Unk0x004ac370(CUnkColourChange* p_change); // scene_colour_morphing.cpp
    void Unk0x004ac500(void* p_unused);             // vertex_colour_clamp.cpp
};

class CUnkTenCopy {
public:
    void Unk0x004ac250(); // short_triples_copy.cpp
};

struct CUnkCountedPair {
    CUnkCountedPair(const CUnkCountedPair& p_other); // counted_pair_copies.cpp

    int m_first;
    int m_second;
};

// The colours of a chunk in the file, and the copy of them.
struct CUnkCountedPair0x004aca90 {
    CUnkCountedPair0x004aca90(CUnkMorphedObject* p_colours)
        : m_first(p_colours), m_second(reinterpret_cast<NiNode*>(new CChunkColorList))
    {
    }
    ~CUnkCountedPair0x004aca90(); // small_vector_math.cpp

    CDaviRCPtr<CUnkMorphedObject> m_first; // 0x00
    CDaviRCPtr<NiNode> m_second; // 0x04
};

class CLeaf0x004b4010 {
public:
    int Unk0x004b4010(int p_unk); // leaf_getters_100.cpp
};

class CUnkChunkRows {
public:
    void Unk0x004b4030(int p_capacity); // row_reserves.cpp

    __forceinline void Add(const CUnkCountedPair0x004aca90& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Unk0x004b4030(reinterpret_cast<CLeaf0x004b4010*>(this)->Unk0x004b4010(m_count + 1));
        }
        new (m_items + m_count) CUnkCountedPair(reinterpret_cast<const CUnkCountedPair&>(p_item));
        m_count++;
    }

    CUnkCountedPair* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkSorted;
int Unk0x004ac640(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key); // quad_and_compare_helpers.cpp

// The constructor that the program folded for all rows.
struct IniUse;
template <>
DaviArray<IniUse*>::DaviArray();

class CDaviIniRawTextEntry;
template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const; // 0x004d9280, one copy for all of them
};

class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940, one copy for many of them

    void* m_object;
};

struct CUnkNewElement {
    CUnkNewElement(CGeomElement* p_element) : m_object(p_element)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkNewElement() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }

    CGeomElement* m_object; // 0x00
};

class CUnkMorphedRow : public DaviArray<IniUse*> {
public:
    typedef int (*Compare)(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key);

    CUnkMorphedRow(Compare p_compare, bool p_unique = true) : m_descending(0), m_compare(p_compare), m_unique(p_unique)
    {
    }

    int Search(const int& p_key, bool& p_found) const
    {
        return reinterpret_cast<const DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString>*>(this)->Search(
            reinterpret_cast<const DaviString&>(p_key), p_found
        );
    }
    int IndexOf(const int& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }
    void InsertAt(int p_index, int p_count, const CUnkNewElement& p_item); // 0x0043c800, not written yet
    int Add(const CUnkNewElement& p_item, const int& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        InsertAt(index, 1, p_item);
        return index;
    }
    CGeomElement* At(int p_index) const { return reinterpret_cast<CGeomElement*>(m_items[p_index]); }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

struct CUnkChunkItem {
    char m_unk0x00[0x14];
    CUnkMorphedObject* m_colours; // 0x14
};

class CUnkMorphedNode : public CUnkMorphedObject {
public:
    char m_unk0x08[0xe0 - 0x08];
    CUnkChunkItem* m_chunks;                                     // 0xe0, of a list of chunks
    union {
        CUnkMorphedNode** m_children;                            // 0xe4, of a group
        int m_chunkCount;                                        // 0xe4, of a list of chunks
    };
    CUnkColorKeys* m_shape;                                      // 0xe8, of a shape
    unsigned int m_size;                                         // 0xec, of a group
};

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

// Holds what is needed to put the colours back: the class is DaviNiSceneColorMorpherData in the game (LIKELY).
class CUnkPairOwner {
public:
    CUnkPairOwner(CUnkMorphedNode* p_node) : m_node(p_node), m_elements(Unk0x004ac640), m_pairs()
    {
        Unk0x004ac810(m_node.Get());
    }
    ~CUnkPairOwner(); // counted_pair_lists.cpp

    void Unk0x004ac810(CUnkMorphedNode* p_node);
    void Morph(CUnkColourChange* p_change)
    {
        for (int i = 0; i < m_elements.Count(); i++) {
            m_elements.At(i)->Morph(p_change);
        }
        for (int j = 0; j < m_pairs.m_count; j++) {
            reinterpret_cast<CUnkPackedColours*>(&m_pairs.m_items[j])->Unk0x004ac370(p_change);
        }
    }
    void Restore(CUnkColourChange* p_change)
    {
        for (int i = 0; i < m_elements.Count(); i++) {
            m_elements.At(i)->Restore();
        }
        for (int j = 0; j < m_pairs.m_count; j++) {
            reinterpret_cast<CUnkPackedColours*>(&m_pairs.m_items[j])->Unk0x004ac500(p_change);
        }
    }

    struct CPairs : public CUnkChunkRows {
        CPairs()
        {
            m_items = 0;
            m_count = 0;
            m_capacity = 0;
        }
    };

    CDaviRCPtr<CUnkMorphedNode> m_node; // 0x00
    CUnkMorphedRow m_elements;          // 0x04
    CPairs m_pairs;                     // 0x1c
};

#pragma auto_inline(off)
// Collects the colours of a node and all below it, unless its text says not to.
// FUNCTION: KNIGHTRIDER 0x004ac810
void CUnkPairOwner::Unk0x004ac810(CUnkMorphedNode* p_node)
{
    unsigned int i; // must stay the first line: that decides the order of the last two reads of each step
    if (Unk0x0048e3d0(p_node, "General", "ExcludeFromColorMorph", "0").ToBool()) {
        return;
    }
    for (i = 0; i < p_node->m_size; i++) {
        CUnkMorphedNode* child = p_node->m_children[i];
        if (child) {
            if (child->IsKindOf(&g_unk0x0065cdb0)) {
                Unk0x004ac810(child);
            }
            else if (child->IsKindOf(&g_unk0x0065cd78)) {
                CUnkColorKeys* keys = child->m_shape;
                if (keys) {
                    int key = reinterpret_cast<int>(keys);
                    if (m_elements.IndexOf(key) < 0) {
                        CUnkNewElement element(new CGeomElement(keys));
                        m_elements.Add(element, key);
                    }
                }
            }
            else if (child->IsKindOf(&g_unk0x0065aab0)) {
                for (int j = 0; j < child->m_chunkCount; j++) {
                    CUnkMorphedObject* colours = child->m_chunks[j].m_colours;
                    if (colours) {
                        CUnkCountedPair0x004aca90 pair(colours);
                        reinterpret_cast<CUnkTenCopy*>(&pair)->Unk0x004ac250();
                        m_pairs.Add(pair);
                    }
                }
            }
        }
    }
}
#pragma auto_inline(on)

class CUnkSceneMorpher {
public:
    void Unk0x004acbd0(CUnkMorphedNode* p_node);

    int m_unk0x00;
    char m_change[0x10]; // 0x04
    bool m_active;       // 0x14
    char m_unk0x15[0x1c - 0x15];
    CUnkPairOwner* m_data; // 0x1c
};

// Gives a scene the colours of this change, or its own again when there is none.
// FUNCTION: KNIGHTRIDER 0x004acbd0
void CUnkSceneMorpher::Unk0x004acbd0(CUnkMorphedNode* p_node)
{
    if (m_active) {
        if (!m_data) {
            m_data = new CUnkPairOwner(p_node);
        }
        m_data->Morph(reinterpret_cast<CUnkColourChange*>(m_change));
    }
    else {
        if (m_data) {
            m_data->Restore(reinterpret_cast<CUnkColourChange*>(m_change));
        }
        delete m_data;
        m_data = 0;
    }
}
