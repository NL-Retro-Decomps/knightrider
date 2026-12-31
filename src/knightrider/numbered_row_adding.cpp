// Numbering an object and keeping it in a row. All names are ours.

#include "davi_array.h"

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
class CDaviGameState;
template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    void* m_object;
};

class CFixedProperty {
public:
    virtual ~CFixedProperty();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    int m_refs; // 0x04
    char m_unk0x08[0x6c - 8];
    int m_unk0x6c;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CFixedProperty* m_object; // 0x00
};

// The row as in davi_array.h, all of it put in place here.
class CUnkNumberedRow {
public:
    __forceinline int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    __forceinline void Reserve(int p_capacity)
    {
        CDaviRCPtr<CFixedProperty>* items =
            (CDaviRCPtr<CFixedProperty>*) operator new(p_capacity * sizeof(CDaviRCPtr<CFixedProperty>));
        CDaviRCPtr<CFixedProperty>* to = items;
        CDaviRCPtr<CFixedProperty>* end = m_items + m_count;
        for (CDaviRCPtr<CFixedProperty>* from = m_items; from != end; from++) {
            new (to) CDaviRCPtr<CDaviGameState>(*reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(from));
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CDaviRCPtr<CFixedProperty>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CDaviRCPtr<CFixedProperty>(p_item);
        m_count++;
    }

    CDaviRCPtr<CFixedProperty>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CUnkNumberingList {
public:
    int Unk0x00488b30(CDaviRCPtr<CFixedProperty> p_object);

    int m_unk0x00;
    CUnkNumberedRow m_rows; // 0x04
    char m_unk0x10[0x50 - 0x10];
    int m_next;             // 0x50
};

#pragma inline_depth(2)
// FUNCTION: KNIGHTRIDER 0x00488b30
int CUnkNumberingList::Unk0x00488b30(CDaviRCPtr<CFixedProperty> p_object)
{
    int number = m_next;
    p_object.m_object->m_unk0x6c = number;
    m_next++;
    m_rows.Add(p_object);
    return number;
}
