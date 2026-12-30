// Adding to lists of counted objects, and giving lines of text to the items they name. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

class CFixedTable : public CDaviRC {
public:
    CFixedTable(const DaviString& p_name); // counted_constructors_two.cpp

    char m_unk0x08[0x20 - 0x08];
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

class CEffectParticle : public CDaviRC {
public:
    CEffectParticle(int p_first, int p_second); // deleting_destructors.cpp

    char m_unk0x08[0x90 - 0x08];
};

// As DaviArray, with everything put in place.
struct CUnkTableRow {
    void Add(CEffectParticle* p_particle)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CEffectParticle>(p_particle);
        m_count++;
    }

    void Add(const CDaviRCPtr<CFixedTable>& p_table)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CFixedTable>(p_table);
        m_count++;
    }

    void Add(CFixedTable* p_table)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CFixedTable>(p_table);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CUnkTableSet {
public:
    CDaviRCPtr<CFixedTable> Unk0x0043ead0(const DaviString& p_name);

    int m_unk0x00;
    CUnkTableRow m_tables; // 0x04
};

// Makes a table with this name and keeps it.
// FUNCTION: KNIGHTRIDER 0x0043ead0
CDaviRCPtr<CFixedTable> CUnkTableSet::Unk0x0043ead0(const DaviString& p_name)
{
    CDaviRCPtr<CFixedTable> table = new CFixedTable(p_name);
    m_tables.Add(table);
    return table;
}

class CUnkTableKeeper {
public:
    void Unk0x00516090(CFixedTable* p_table);

    int m_unk0x00[2];
    CUnkTableRow m_tables; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00516090
void CUnkTableKeeper::Unk0x00516090(CFixedTable* p_table)
{
    CDaviRCPtr<CFixedTable> table(p_table);
    m_tables.Add(table.Get());
}

class CUnkTitledPanel {
public:
    void Unk0x00420c40(int p_unk); // string_holders.cpp
};

class CUnkOwnedPanel : public CDaviRC {
public:
    char m_unk0x08[0x94 - 0x08];
    void* m_owner; // 0x94
};

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CDaviRCPtr<CUnkOwnedPanel> >::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkPanelList {
public:
    void Unk0x00420a50(const CDaviRCPtr<CUnkOwnedPanel>& p_panel, int p_unk);

    char m_unk0x00[0x08];
    DaviArray<CDaviRCPtr<CUnkOwnedPanel> > m_panels; // 0x08
};

// Takes a panel in and lays it out.
// Does not match yet: the growth of the list has another shape and destroys the old items through another function.
// FUNCTION: KNIGHTRIDER 0x00420a50
void CUnkPanelList::Unk0x00420a50(const CDaviRCPtr<CUnkOwnedPanel>& p_panel, int p_unk)
{
    p_panel->m_owner = this;
    reinterpret_cast<CUnkTitledPanel*>(p_panel.Get())->Unk0x00420c40(p_unk);
    m_panels.Add(p_panel);
}

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp

    DaviString m_text;
};

struct CUnkIniLines {
    int m_unk0x00;
    DaviArray<CUnkIniLine*> m_lines; // 0x04
};

class CUnkNamedReader {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(CUnkIniLine* p_line); // 0x08

    char m_unk0x04[0x0c - 0x04];
    const DaviString& Name() const { return m_name; }

    DaviString m_name; // 0x0c
};

class CUnkReaderRow : public DaviArray<CUnkNamedReader*> {
public:
    CUnkNamedReader* Find(const DaviString& p_name)
    {
        for (int i = 0; i < Count(); i++) {
            if (!_strcmpi((*this)[i]->Name().Text(), p_name.Text())) {
                return (*this)[i];
            }
        }
        return 0;
    }
};

class CUnkReaderSet {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Done(int p_count); // 0x54

    void Unk0x00492320(const CUnkIniLines* p_lines);

    char m_unk0x04[0xdc - 0x04];
    CUnkReaderRow m_readers; // 0xdc
    char m_unk0xe8[0x219 - 0xe8];
    bool m_reading; // 0x219
};

// Gives every line to the reader with the name in front of its '='.
// Does not match yet: the original keeps the object and the two counters in other registers.
// FUNCTION: KNIGHTRIDER 0x00492320
void CUnkReaderSet::Unk0x00492320(const CUnkIniLines* p_lines)
{
    int i = 0;
    m_reading = true;
    for (; i < p_lines->m_lines.Count(); i++) {
        CUnkIniLine* line = p_lines->m_lines[i];
        CUnkNamedReader* reader = m_readers.Find(line->Unk0x004dd820());
        if (reader) {
            reader->Read(line);
        }
    }
    m_reading = false;
    Done(i);
}

class CUnkParticleSet {
public:
    CEffectParticle* Unk0x004f4620(int p_first, int p_second);

    char m_unk0x00[0xd4];
    CUnkTableRow m_particles; // 0xd4
};

// Makes a particle and keeps it.
// FUNCTION: KNIGHTRIDER 0x004f4620
CEffectParticle* CUnkParticleSet::Unk0x004f4620(int p_first, int p_second)
{
    CDaviRCPtr<CEffectParticle> particle(new CEffectParticle(p_first, p_second));
    m_particles.Add(particle.Get());
    return particle.Get();
}
