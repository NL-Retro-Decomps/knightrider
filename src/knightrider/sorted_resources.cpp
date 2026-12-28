// The three stores of sound definitions: they keep their entries in the order of their names, and make one
// when it is asked for the first time. CSoundDef2d, CSoundDef3d and CSoundDefMusic are the game's names
// (from its RTTI); the store, its functions and the members are ours.

#include "davi_rc.h"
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
    CSoundDef2d(void* p_name, void* p_unk);
};

class CSoundDef3d : public CUnkResource {
public:
    CSoundDef3d(void* p_name, void* p_unk);
};

class CSoundDefMusic : public CUnkResource {
public:
    CSoundDefMusic(void* p_name, void* p_unk);
};

// The linker kept one copy of equal searches, the one of ini_file_system.cpp: it is declared here, so that
// the stores call it too.
typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkSearch;
template <>
int CUnkSearch::Search(const DaviString& p_key, bool& p_found) const;

// Likewise for the insert: all three call the same one.
typedef DaviArray<CDaviRCPtr<CSoundDef2d> > CUnkInsert;

// A store has the members of a DaviSortedArray.
template <class T>
class CUnkResourceStore : public DaviArray<CDaviRCPtr<T> > {
public:
    CDaviRCPtr<T> FindOrAdd(const DaviString& p_name, int p_unk);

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
CDaviRCPtr<T> CUnkResourceStore<T>::FindOrAdd(const DaviString& p_name, int p_unk)
{
    CDaviRCPtr<T> entry;
    int index = IndexOf(p_name);
    if (index < 0) {
        T* made = new T(const_cast<DaviString*>(&p_name), reinterpret_cast<void*>(p_unk));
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

// TEMPLATE: KNIGHTRIDER 0x004d9340
// DaviArray<CDaviRCPtr<CSoundDef2d> >::Insert
