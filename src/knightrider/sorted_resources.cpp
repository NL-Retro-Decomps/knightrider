// The three stores of sound definitions: they keep their entries in the order of their names, and make one
// when it is asked for the first time. CSoundDef2d, CSoundDef3d and CSoundDefMusic are the game's names
// (from its RTTI); the store, its functions and the members are ours.

#include "davi_rc.h"
#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_file.h"

class CUnkResource : public CDaviRC {
public:
    virtual void Unk0x04();

    int m_unk0x08;       // 0x08
    DaviString m_name;   // 0x0c
    char m_unk0x10[0x28 - 0x10];
};

// Declared as in deleting_destructors.cpp as far as the constructor's name needs.
class CSoundDef2d : public CUnkResource {
public:
    CSoundDef2d(const DaviString& p_name, bool p_stream);
};

class CSoundDef3d : public CUnkResource {
public:
    CSoundDef3d(const DaviString& p_name, bool p_stream);
};

class CSoundDefMusic : public CUnkResource {
public:
    CSoundDefMusic(const DaviString& p_name, bool p_stream);
};

// The linker kept one copy of equal searches, the one of ini_file_system.cpp: it is declared here, so that
// the stores call it too.
typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;
template <>
int CUnkSearch::Search(const DaviString& p_key, bool& p_found) const;

// Likewise for the insert: all three call the same one.
typedef DaviArray<CDaviRCPtr<CSoundDef2d> > CUnkInsert;

template <class T>
inline T* AllocateRow(int& p_capacity)
{
    int size = p_capacity * sizeof(T);
    int given;
    T* items = (T*) DaviMemory::Get()->Allocate(size, &given);
    if (items && given != size) {
        p_capacity = (unsigned int) given / sizeof(T);
    }
    return items;
}

template <class T>
inline void FreeRow(T* p_items, int p_capacity)
{
    DaviMemory::Get()->Free(p_items, p_capacity * sizeof(T));
}

// Does not match yet: the registers of the two branches that do not take a new block differ.
// Unlike the other rows, this one takes its block from the pools, and keeps the room that was given.
// FUNCTION: KNIGHTRIDER 0x004d9340
template <>
void CUnkInsert::Insert(CDaviRCPtr<CSoundDef2d>* p_where, int p_count, const CDaviRCPtr<CSoundDef2d>& p_item)
{
    CDaviRCPtr<CSoundDef2d>* end = m_items + m_count;
    if (m_count + p_count > m_capacity) {
        int capacity = NextCapacity(m_count + p_count);
        CDaviRCPtr<CSoundDef2d>* items = AllocateRow<CDaviRCPtr<CSoundDef2d> >(capacity);
        CDaviRCPtr<CSoundDef2d>* to = CopyItems(m_items, p_where, items);
        to = FillItems(p_item, p_count, to);
        CopyItems(p_where, end, to);
        DestroyItems(m_items, end);
        FreeRow(m_items, m_capacity);
        m_items = items;
        m_count += p_count;
        m_capacity = capacity;
        return;
    }
    else {
        int after = end - p_where;
        if (after < p_count) {
            CopyItems(p_where, end, p_where + p_count);
            FillItems(p_item, p_count - after, end);
            AssignItems(p_item, after, p_where);
        }
        else if (p_count > 0) {
            CopyItems(end - p_count, end, end);
            MoveItemsUp(p_where, end - p_count, end);
            AssignItems(p_item, p_count, p_where);
        }
    }
    m_count += p_count;
}

// A store has the members of a DaviSortedArray.
template <class T>
class CUnkResourceStore : public DaviArray<CDaviRCPtr<T> > {
public:
    CDaviRCPtr<T> FindOrAdd(const DaviString& p_name, bool p_stream);

    int Search(const DaviString& p_key, bool& p_found) const
    {
        return reinterpret_cast<const CUnkSearch*>(this)->Search(p_key, p_found);
    }

    int IndexOf(const DaviString& p_name) const
    {
        bool found;
        int index = Search(p_name, found);
        return found ? index : -1;
    }

    int Add(const CDaviRCPtr<T>& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<CUnkInsert*>(this)->InsertAt(index, reinterpret_cast<const CDaviRCPtr<CSoundDef2d>&>(p_item));
        return index;
    }

    int m_descending; // 0x0c
    void* m_compare;  // 0x10
    bool m_unique;    // 0x14
};

template <class T>
inline void Assign(CDaviRCPtr<T>& p_entry, T* p_object)
{
    p_entry = p_object;
}

template <class T>
CDaviRCPtr<T> CUnkResourceStore<T>::FindOrAdd(const DaviString& p_name, bool p_stream)
{
    CDaviRCPtr<T> entry;
    int index = IndexOf(p_name);
    if (index < 0) {
        T* made = new T(p_name, p_stream);
        Assign(entry, made);
        made->Unk0x04();
        Add(entry, entry->m_name.Text());
    }
    else {
        entry = (*this)[index];
    }
    return entry;
}

template class CUnkResourceStore<CSoundDef2d>;
template class CUnkResourceStore<CSoundDef3d>;
template class CUnkResourceStore<CSoundDefMusic>;

// TEMPLATE: KNIGHTRIDER 0x004d8930
// CUnkResourceStore<CSoundDef2d>::FindOrAdd

// TEMPLATE: KNIGHTRIDER 0x004d8a90
// CUnkResourceStore<CSoundDef3d>::FindOrAdd

// TEMPLATE: KNIGHTRIDER 0x004d8bf0
// CUnkResourceStore<CSoundDefMusic>::FindOrAdd

// TEMPLATE: KNIGHTRIDER 0x004b3b80
// CUnkResourceStore<CSoundDef2d>::IndexOf
