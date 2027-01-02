// Keeps the places where the cars start in order. CDaviGameObjectStartPositionType is the game's name; the other names are
// ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkRefObject {
public:
    virtual ~CUnkRefObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The copy of a start copies one byte of a base without members first, as in record_copies.cpp.
struct CUnkStartNoMembers {};

struct CUnkStartOrder {
    int m_order; // 0x00
};

// Where one car starts; start_position.cpp reads it.
class CUnk0x00501b00 : public CUnkStartNoMembers, public CUnkStartOrder {
public:
    CUnk0x00501b00(const CUnk0x00501b00& p_other)
        : CUnkStartNoMembers(p_other), CUnkStartOrder(p_other), m_car(p_other.m_car), m_unk0x08(p_other.m_unk0x08),
          m_unk0x0c(p_other.m_unk0x0c), m_unk0x10(p_other.m_unk0x10), m_unk0x14(p_other.m_unk0x14)
    {
    }

    DaviString m_car;                    // 0x04
    CDaviRCPtr<CUnkRefObject> m_unk0x08; // 0x08
    int m_unk0x0c;                       // 0x0c
    int m_unk0x10;                       // 0x10
    int m_unk0x14;                       // 0x14
};

// The helpers of the row, under the names that they have where they are written. They all work on the class above.
struct CUnkNamedObject;
struct CUnkNamedSlot;

struct CUnkNamedRecord {
    CUnkNamedRecord(const CUnkNamedRecord& p_other); // record_copies.cpp

    int m_unk0x00[6];
};

CUnkNamedRecord* Unk0x00518cb0(CUnkNamedRecord* p_first, CUnkNamedRecord* p_last, CUnkNamedRecord* p_to); // record_copies.cpp
// leaf_methods_thirteen.cpp
CUnkNamedObject* Unk0x00518f00(const CUnkNamedObject* p_from, const CUnkNamedObject* p_end, CUnkNamedObject* p_to);
CUnkNamedObject* Unk0x00518f70(const CUnkNamedObject& p_item, int p_count, CUnkNamedObject* p_to);
void Unk0x00518fe0(const CUnkNamedObject& p_item, int p_count, CUnkNamedObject* p_to);
void Unk0x00519060(CUnkNamedObject* p_from, CUnkNamedObject* p_end, CUnkNamedObject* p_to);
void Unk0x00518d40(CUnkNamedSlot* p_first, CUnkNamedSlot* p_last); // leaf_methods_three.cpp

class CLeaf0x00518830 {
public:
    int Unk0x00518830(int p_needed); // leaf_getters_100b.cpp: the capacity to grow to
};

typedef CUnk0x00501b00 CUnkStart;

inline CUnkStart* CopyStarts(const CUnkStart* p_from, const CUnkStart* p_end, CUnkStart* p_to)
{
    return reinterpret_cast<CUnkStart*>(
        Unk0x00518f00(
            reinterpret_cast<const CUnkNamedObject*>(p_from), reinterpret_cast<const CUnkNamedObject*>(p_end),
            reinterpret_cast<CUnkNamedObject*>(p_to)));
}

inline void AssignStarts(const CUnkStart& p_item, int p_count, CUnkStart* p_to)
{
    Unk0x00518fe0(reinterpret_cast<const CUnkNamedObject&>(p_item), p_count, reinterpret_cast<CUnkNamedObject*>(p_to));
}

// A growing row, as in davi_array.h.
class CUnkStartRow {
public:
    __forceinline void Insert(CUnkStart* p_where, int p_count, const CUnkStart& p_item)
    {
        CUnkStart* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = reinterpret_cast<CLeaf0x00518830*>(this)->Unk0x00518830(m_count + p_count);
            CUnkStart* items = static_cast<CUnkStart*>(operator new(capacity * sizeof(CUnkStart)));
            // Not through CopyStarts: then m_items is read too early.
            CUnkStart* to = reinterpret_cast<CUnkStart*>(
                Unk0x00518f00(
                    reinterpret_cast<const CUnkNamedObject*>(m_items), reinterpret_cast<const CUnkNamedObject*>(p_where),
                    reinterpret_cast<CUnkNamedObject*>(items)));
            for (int i = p_count; i-- > 0; to++) {
                new (to) CUnkNamedRecord(reinterpret_cast<const CUnkNamedRecord&>(p_item));
            }
            CopyStarts(p_where, end, to);
            Unk0x00518d40(reinterpret_cast<CUnkNamedSlot*>(m_items), reinterpret_cast<CUnkNamedSlot*>(end));
            operator delete(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyStarts(p_where, end, p_where + p_count);
                Unk0x00518f70(
                    reinterpret_cast<const CUnkNamedObject&>(p_item), p_count - tail,
                    reinterpret_cast<CUnkNamedObject*>(end));
                AssignStarts(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyStarts(end - p_count, end, end);
                Unk0x00519060(
                    reinterpret_cast<CUnkNamedObject*>(p_where), reinterpret_cast<CUnkNamedObject*>(end - p_count),
                    reinterpret_cast<CUnkNamedObject*>(end));
                AssignStarts(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }

    __forceinline void Add(const CUnkStart& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x5555555) {
                capacity = 0x5555555;
            }
            CUnkStart* items = static_cast<CUnkStart*>(operator new(capacity * sizeof(CUnkStart)));
            Unk0x00518cb0(
                reinterpret_cast<CUnkNamedRecord*>(m_items), reinterpret_cast<CUnkNamedRecord*>(m_items + m_count),
                reinterpret_cast<CUnkNamedRecord*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkStart(p_item);
        m_count++;
    }

    void InsertAt(int p_index, const CUnkStart& p_item) { Insert(m_items + p_index, 1, p_item); }
    CUnkStart& operator[](int p_index) { return m_items[p_index]; }
    int Count() const { return m_count; }

    CUnkStart* m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

class CDaviGameObjectStartPositionType {
public:
    void Unk0x005018c0(CUnk0x00501b00* p_start);

    char m_unk0x00[0x34];
    CUnkStartRow m_starts; // 0x34
};

// Puts a start before the first one with a higher number, or else at the end.
// FUNCTION: KNIGHTRIDER 0x005018c0
void CDaviGameObjectStartPositionType::Unk0x005018c0(CUnk0x00501b00* p_start)
{
    for (int i = 0; i < m_starts.Count(); i++) {
        if (p_start->m_order < m_starts[i].m_order) {
            m_starts.InsertAt(i, *p_start);
            return;
        }
    }
    m_starts.Add(*p_start);
}
