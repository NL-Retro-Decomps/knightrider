// The property that puts a progress item in a progress control. The class names are the game's (from its RTTI); the
// member and method names are ours.

#include "davi_array.h" // for placement new

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CDaviMenuControlProgressItem;

// The row of davi_array.h, with its growth forced inline: the original calls neither helper here.
class CUnkProgressItems {
public:
    // Takes the first of these out of the row.
    void Take(CDaviMenuControlProgressItem* p_item)
    {
        for (int i = 0; i < m_count; i++) {
            if (m_items[i] == p_item) {
                reinterpret_cast<DaviArray<CDaviMenuControlProgressItem*>*>(this)->Remove(i, 1);
                break;
            }
        }
    }

    __forceinline void Add(CDaviMenuControlProgressItem* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviMenuControlProgressItem** items =
                (CDaviMenuControlProgressItem**) operator new(capacity * sizeof(CDaviMenuControlProgressItem*));
            CDaviMenuControlProgressItem** to = items;
            CDaviMenuControlProgressItem** end = m_items + m_count;
            for (CDaviMenuControlProgressItem** from = m_items; from != end; from++) {
                new (to) (CDaviMenuControlProgressItem*)(*from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) (CDaviMenuControlProgressItem*)(p_item);
        m_count++;
    }

    CDaviMenuControlProgressItem** m_items; // 0x00
    int m_count;                            // 0x04
    int m_capacity;                         // 0x08
};

class CDaviMenuControlProgress : public CDaviMenuControl {
public:
    char m_unk0x04[0x21c - 0x04];
    CUnkProgressItems m_items; // 0x21c
};

struct CUnkControlRef {
    char m_unk0x00[0x08];
    CDaviMenuControl* m_control; // 0x08
};

class CDaviMenuControlProgressItem : public CDaviMenuControl {
public:
    CDaviMenuControl* Parent() const { return m_parent ? m_parent->m_control : 0; }

    char m_unk0x04[0x2b0 - 0x04];
    CUnkControlRef* m_parent; // 0x2b0
};

// GLOBAL: KNIGHTRIDER 0x00633b28
// ??_R0?AVCDaviMenuControl@@@8

// GLOBAL: KNIGHTRIDER 0x00639d68
// ??_R0?AVCDaviMenuControlProgressItem@@@8

// GLOBAL: KNIGHTRIDER 0x00639d30
// ??_R0?AVCDaviMenuControlProgress@@@8

class CDaviMenuPropertyProgressControl {
public:
    bool Unk0x0049c2d0(CUnkControlRef* p_control);

    char m_unk0x00[0x08];
    CDaviMenuControl* m_field; // 0x08
    CDaviMenuControl* Field() const { return m_field; }
};

// FUNCTION: KNIGHTRIDER 0x0049c2d0
bool CDaviMenuPropertyProgressControl::Unk0x0049c2d0(CUnkControlRef* p_control)
{
    CDaviMenuControlProgressItem* item = dynamic_cast<CDaviMenuControlProgressItem*>(Field());
    if (item) {
        CDaviMenuControl* target = 0;
        CDaviMenuControlProgress* old = dynamic_cast<CDaviMenuControlProgress*>(item->Parent());
        if (old) {
            old->m_items.Take(item);
        }
        if (p_control) {
            target = p_control->m_control;
        }
        CDaviMenuControlProgress* progress = dynamic_cast<CDaviMenuControlProgress*>(target);
        if (progress) {
            progress->m_items.Add(item);
        }
    }
    return true;
}
