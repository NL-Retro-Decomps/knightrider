// The cells and characters of the grid in which a text is edited: finding their nodes and showing a character. The
// names CDaviMenuControlEditGrid, CDaviMenuControlEditGridCell, CDaviMenuText and CDaviGameObject are the game's (from
// its RTTI); members, functions and the other names are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "node_pointer.h"

// GLOBAL: KNIGHTRIDER 0x00639898
// ??_R0?AVCDaviMenuText@@@8

class CUnkNode;
void* Unk0x004bac50(CUnkNode* p_node); // leaf_methods_three.cpp: the object that belongs to a node

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_parent; // 0x04
};

extern int g_unk0x0065cdb0; // name_links.cpp: the type of a group

// A node of the scene, with what a group has.
class NiNode {
public:
    virtual void V00();
    virtual const CUnkNodeKind* Kind() const; // vtable+0x04

    bool IsGroup() const
    {
        for (const CUnkNodeKind* kind = Kind(); kind; kind = kind->m_parent) {
            if (kind == reinterpret_cast<const CUnkNodeKind*>(&g_unk0x0065cdb0)) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    NiNode** m_children; // 0xe4
    char m_unk0xe8[0xf0 - 0xe8];
    unsigned int m_count; // 0xf0
};

static inline NiNode* AsGroup(NiNode* p_node)
{
    return p_node->IsGroup() ? p_node : 0;
}

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc8 - 0x04];
};

class CUnkCallee0x004a4630 {
public:
    void Unk0x004a4630(); // small_methods.cpp: makes the picture of the text
};

// The maker of a text's picture, as far as this file sets it.
class CUnkShownText {
public:
    void SetText(const DaviString& p_text)
    {
        if (m_text != p_text) {
            m_text = p_text;
            m_changed = true;
        }
    }
    void SetShown(int p_shown)
    {
        if (m_shown != p_shown) {
            m_shown = p_shown;
            m_changed = true;
        }
    }

    char m_unk0x00[0x48];
    DaviString m_text; // 0x48
    int m_shown;       // 0x4c: LIKELY the number of characters shown, -1 for all
    bool m_unk0x50;    // 0x50
    bool m_changed;    // 0x51
};

class CDaviMenuText : public CDaviGameObject {
public:
    CUnkShownText m_generator; // 0xc8
};

class CDaviMenuControlEditGridCell : public CDaviRC {
public:
    // widget_z_edit_grid_cell.cpp
    CDaviMenuControlEditGridCell(CDaviRCPtr<NiNode> p_picture, int p_unk0x10, int p_unk0x14);

    void Unk0x00497de0(NiNode* p_node);

    char m_unk0x08[0x18 - 0x08];
    char m_character; // 0x18
    bool m_unk0x19;   // 0x19
};

// Gives the character of the cell to every text below a node.
// FUNCTION: KNIGHTRIDER 0x00497de0
void CDaviMenuControlEditGridCell::Unk0x00497de0(NiNode* p_node)
{
    if (p_node) {
        CDaviGameObject* object =
            static_cast<CDaviGameObject*>(Unk0x004bac50(reinterpret_cast<CUnkNode*>(p_node)));
        if (object) {
            CDaviMenuText* text = dynamic_cast<CDaviMenuText*>(object);
            if (text) {
                DaviString character(m_character, 1);
                CUnkShownText* generator = &text->m_generator;
                generator->SetText(character);
                generator->SetShown(-1);
                reinterpret_cast<CUnkCallee0x004a4630*>(generator)->Unk0x004a4630();
            }
        }
        for (unsigned int i = 0; i < p_node->m_count; i++) {
            NiNode* child = p_node->m_children[i];
            if (child && child->IsGroup()) {
                Unk0x00497de0(AsGroup(child));
            }
        }
    }
}

struct CUnkMenuValue;

// The row is emptied by a function of its own (menu_properties.cpp).
template <>
class DaviArray<CUnkMenuValue> {
public:
    void Clear(bool p_free);
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As DaviArray, with the adding put in place.
struct CUnkCellRow {
    void Clear(bool p_free) { reinterpret_cast<DaviArray<CUnkMenuValue>*>(this)->Clear(p_free); }

    void Add(const CDaviRCPtr<CDaviMenuControlEditGridCell>& p_cell)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * sizeof(*m_items));
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CDaviMenuControlEditGridCell>(p_cell);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

// The scene of the control; its function at 0x50 finds a node by name.
class CUnkGridScene {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24();
    virtual void V28(), V2c(), V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c();
    virtual NiNode* Find(const char* p_name); // vtable+0x50
};

class CDaviMenuControlEditGrid {
public:
    void Unk0x00498410();
    void Unk0x004985d0();

    CUnkGridScene* Scene() const { return m_hasScene ? m_scene : 0; }

    char m_unk0x00[0x70];
    DaviString m_name; // 0x70
    char m_unk0x74[0x94 - 0x74];
    bool m_hasScene;        // 0x94
    CUnkGridScene* m_scene; // 0x98
    char m_unk0x9c[0x468 - 0x9c];
    int m_columns; // 0x468
    char m_unk0x46c[0x4a0 - 0x46c];
    int m_rows; // 0x4a0
    char m_unk0x4a4[0x4ac - 0x4a4];
    CUnkCellRow m_cells; // 0x4ac
    char m_unk0x4b8[0x4ec - 0x4b8];
    int m_length; // 0x4ec
    char m_unk0x4f0[0x4f8 - 0x4f0];
    CUnkCellRow m_characters; // 0x4f8
};

static inline NiNode* FindGroup(CUnkGridScene* p_scene, const DaviString& p_name)
{
    NiNode* node = p_scene->Find(p_name.Text());
    return node ? AsGroup(node) : 0;
}

// Collects the nodes of the characters of the text.
// FUNCTION: KNIGHTRIDER 0x00498410
void CDaviMenuControlEditGrid::Unk0x00498410()
{
    m_characters.Clear(false);
    for (int i = 0; i < m_length; i++) {
        DaviString name;
        name = DaviString::Format("%sChar_%02u", m_name.Text(), i);
        NiNode* node = FindGroup(Scene(), name);
        m_characters.Add(new CDaviMenuControlEditGridCell(node, i, 0));
    }
}

// Collects the nodes of the cells from which the characters are chosen.
// FUNCTION: KNIGHTRIDER 0x004985d0
void CDaviMenuControlEditGrid::Unk0x004985d0()
{
    m_cells.Clear(false);
    for (int row = 0; row < m_rows; row++) {
        for (int column = 0; column < m_columns; column++) {
            DaviString name;
            name = DaviString::Format("%sCell_%02u_%02u", m_name.Text(), column, row);
            NiNode* node = FindGroup(Scene(), name);
            m_cells.Add(new CDaviMenuControlEditGridCell(node, column, row));
        }
    }
}
