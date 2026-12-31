// Adding parts to an array of the engine that reuses its empty places. All the names here are ours.

class CUnkHullPart {
public:
    virtual ~CUnkHullPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x1c - 0x08];
    unsigned short m_flags; // 0x1c
};

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(CUnkHullPart* p_part) : m_object(p_part)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHullPartPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(const CUnkHullPartPtr& p_other); // target_settings.cpp
    bool operator==(const CUnkHullPartPtr& p_other) const { return m_object == p_other.m_object; }

    CUnkHullPart* m_object; // 0x00
};

class CUnkPartArray {
public:
    virtual ~CUnkPartArray();

    unsigned int Unk0x0043bae0(unsigned int p_index, const CUnkHullPartPtr& p_part);
    void Add(const CUnkHullPartPtr& p_part)
    {
        if (p_part == 0) {
            return;
        }
        for (unsigned int i = 0; i < m_size; i++) {
            if (m_parts[i] == 0) {
                m_parts[i] = p_part;
                m_used++;
                return;
            }
        }
        Unk0x0043bae0(m_size, p_part);
    }

    CUnkHullPartPtr* m_parts; // 0x04
    unsigned int m_capacity;  // 0x08
    unsigned int m_size;      // 0x0c
    unsigned int m_used;      // 0x10
};

// Makes the array larger when needed and sets the entry (it has the texts of SetAt in counted_slot_arrays.cpp).
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0043bae0
unsigned int CUnkPartArray::Unk0x0043bae0(unsigned int p_index, const CUnkHullPartPtr& p_part)
{
    return p_index;
}
#pragma auto_inline(on)

struct CUnkPartHolder {
    char m_unk0x00[0x180];
    CUnkPartArray m_array; // 0x180
};

class CUnkThreeParts {
public:
    void Unk0x004801c0(CUnkPartHolder* p_holder);

    char m_unk0x00[0x90];
    CUnkHullPart* m_parts[3]; // 0x90
    char m_unk0x9c[0xd4 - 0x9c];
    bool m_on; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x004801c0
void CUnkThreeParts::Unk0x004801c0(CUnkPartHolder* p_holder)
{
    if (m_on) {
        for (int i = 0; i < 3; i++) {
            CUnkHullPart* part = m_parts[i];
            p_holder->m_array.Add(CUnkHullPartPtr(part));
            part->m_flags |= 1;
        }
    }
}

struct CUnkCell {
    char m_unk0x00[0x08];
    CUnkHullPart* m_part; // 0x08
};

class CUnkCellGrid {
public:
    void Unk0x0048b240();

    char m_unk0x00[0x10];
    CUnkCell** m_cells;  // 0x10
    unsigned int m_wide; // 0x14
    unsigned int m_high; // 0x18
    int m_unk0x1c;
    CUnkPartHolder* m_holder; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x0048b240
void CUnkCellGrid::Unk0x0048b240()
{
    for (unsigned int i = 0; i < m_wide * m_high; i++) {
        CUnkHullPart* part = m_cells[i]->m_part;
        CUnkPartHolder* holder = m_holder;
        holder->m_array.Add(CUnkHullPartPtr(part));
        part->m_flags |= 1;
    }
}
