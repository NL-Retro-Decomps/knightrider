// Pairing the nodes of two scenes for CDaviPropertyChanger. The class names with CDavi are the game's (from its RTTI);
// the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// Counts its own references: its release does not mark the count.
class CUnkPairedNode {
public:
    virtual ~CUnkPairedNode();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x004820c0;
bool Unk0x005024b0(CUnk0x004820c0* p_left, CUnk0x004820c0* p_right); // vehicle_sound_switches.cpp: equal names

// The nodes below a node whose texture can change, and the one that is looked at.
class CUnkFourWords {
public:
    CUnkFourWords(int p_unk); // vehicle_sound_switches.cpp

    void First() { m_index = 0; }
    void Next() { m_index++; }
    bool AtEnd() const { return m_index == m_nodes.Count(); }
    CUnkPairedNode* Current() const { return m_nodes[m_index]; }

    DaviArray<CUnkPairedNode*> m_nodes; // 0x00
    int m_index;                        // 0x0c
};

class CDaviPropertyChangeItem : public CDaviRC {
public:
    CDaviPropertyChangeItem(CUnk0x004820c0* p_property, void* p_unk, bool p_unk0x48); // property_change_item_end.cpp

    char m_unk0x08[0x50 - 0x08];
};

struct IniSection;
class CUnkRowObject;

// The growth is a call to the copies the linker kept (ini_file.cpp, row_growth_and_walks.cpp).
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity);
};

struct CUnkChangeRow {
    void Add(const CDaviRCPtr<CDaviPropertyChangeItem>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviPropertyChangeItem>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviPropertyChangeItem>* m_items; // 0x00
    int m_count;                                  // 0x04
    int m_capacity;                               // 0x08
};

class CDaviPropertyChanger : public CDaviRC {
public:
    void Unk0x00502310(int p_unk0, int p_unk1);

    CUnkChangeRow m_items; // 0x08
};

// Makes an item for every node of the first scene that has a node with the same name in the second.
// FUNCTION: KNIGHTRIDER 0x00502310
void CDaviPropertyChanger::Unk0x00502310(int p_unk0, int p_unk1)
{
    CUnkFourWords nodes(p_unk0);
    CUnkFourWords others(p_unk1);
    while (!nodes.AtEnd()) {
        others.First();
        CDaviRCPtr<CUnkPairedNode> node = nodes.Current();
        while (!others.AtEnd()) {
            CDaviRCPtr<CUnkPairedNode> other = others.Current();
            if (Unk0x005024b0(reinterpret_cast<CUnk0x004820c0*>(other.Get()),
                              reinterpret_cast<CUnk0x004820c0*>(node.Get()))) {
                m_items.Add(
                    new CDaviPropertyChangeItem(reinterpret_cast<CUnk0x004820c0*>(node.Get()), other.Get(), false));
                break;
            }
            others.Next();
        }
        nodes.Next();
    }
}
