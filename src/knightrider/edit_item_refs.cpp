// The same as carousel_items.cpp, for a text field. The names with DaviMenu are the game's (from its RTTI), the
// others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CDaviMenuAnimationRef;

struct CUnkEditRefRow {
    void Append(CDaviMenuAnimationRef* const& p_item)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviMenuAnimationRef** items =
                (CDaviMenuAnimationRef**) operator new(capacity * sizeof(CDaviMenuAnimationRef*));
            CDaviMenuAnimationRef** to = items;
            CDaviMenuAnimationRef** end = m_items + m_count;
            for (CDaviMenuAnimationRef** from = m_items; from != end; from++) {
                new (to) CDaviMenuAnimationRef*(*from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_item);
        m_count++;
    }
    CDaviMenuAnimationRef** m_items;
    int m_count;
    int m_capacity;
};

struct CUnkEditAnimation {
    void Add(CDaviMenuAnimationRef* p_ref);
    char m_unk0x00[0x1c];
    CUnkEditRefRow m_refs;
};

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

class CDaviMenuControlEdit : public CDaviMenuControl {
public:
    char m_unk0x04[0x3cc - 4];
    CUnkEditAnimation* m_animation;
    char m_unk0x3d0[0x466 - 0x3d0];
    char m_shown;
};

class CDaviMenuAnimationRef : public CDaviRC {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e);
    CUnkEditAnimation* m_animation;
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
};

inline void CUnkEditAnimation::Add(CDaviMenuAnimationRef* p_ref)
{
    if (p_ref) {
        p_ref->m_animation = this;
        m_refs.Append(p_ref);
    }
}

class CDaviMenuPropertyEditItem {
public:
    void Unk0x00496370(char p_value);
    void Unk0x00496490(char p_value);
    int m_unk0x00[2];
    CDaviMenuControl* m_control;
    CDaviMenuControl* Control() const { return m_control; }
};

class CDaviMenuAnimationEditRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationEditRef(CDaviMenuPropertyEditItem* p_property, char p_from, char p_to, bool p_unk0x0c,
        bool p_unk0x0d, bool p_unk0x0e) : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e),
            m_property(p_property), m_value(p_to), m_from(p_from), m_to(p_to), m_edit(0)
    {
        m_edit = dynamic_cast<CDaviMenuControlEdit*>(p_property->Control());
    }
    CDaviMenuPropertyEditItem* m_property;
    char m_value;
    char m_unk0x15[3];
    char m_from;
    char m_to;
    CDaviRCPtr<CDaviRC> m_unk0x1c;
    CDaviMenuControlEdit* m_edit;
};

// The value at once.
// FUNCTION: KNIGHTRIDER 0x00496370
void CDaviMenuPropertyEditItem::Unk0x00496370(char p_value)
{
    CDaviMenuControlEdit* edit = dynamic_cast<CDaviMenuControlEdit*>(m_control);
    if (edit) {
        CDaviMenuAnimationEditRef* ref = new CDaviMenuAnimationEditRef(this, p_value, p_value, true, true, false);
        edit->m_animation->Add(ref);
    }
}

// From the value that is shown to another one.
// FUNCTION: KNIGHTRIDER 0x00496490
void CDaviMenuPropertyEditItem::Unk0x00496490(char p_value)
{
    CDaviMenuControlEdit* edit = dynamic_cast<CDaviMenuControlEdit*>(m_control);
    if (edit) {
        CDaviMenuAnimationEditRef* ref = new CDaviMenuAnimationEditRef(this, edit->m_shown, p_value, false, false,
            true);
        edit->m_animation->Add(ref);
    }
}
