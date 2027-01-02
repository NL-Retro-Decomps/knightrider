// Looking a held object up by its name. All names are ours.

#include "davi_rc.h"
#include "davi_string.h"

#include <string.h>

struct CUnkHeldCount : public CDaviRC {
    int Count() const { return m_refs; }
};

// What can be held: the reference to it counts the holders.
class CUnkNamedHeld {
public:
    virtual void Delete(int p_flags);
    int Others() const { return static_cast<CUnkHeldCount*>(m_prop)->Count() - 1; }

    CDaviRC* m_prop;    // 0x04
    DaviString m_name;  // 0x08
    int m_value;        // 0x0c
};

class CUnkHeldRef : public CDaviRC {
public:
    CUnkNamedHeld* m_object; // 0x08
};

struct CUnkHeldPtr {
    CUnkHeldPtr(const CUnkHeldPtr& p_other) : m_ref(p_other.m_ref)
    {
        if (m_ref) {
            m_ref->AddRef();
        }
    }
    __forceinline ~CUnkHeldPtr()
    {
        if (m_ref && m_ref->m_object) {
            CUnkNamedHeld* object = m_ref->m_object;
            if (object->m_prop) {
                if (object->Others() == 1) {
                    object->Delete(object->Others());
                }
            }
        }
        if (m_ref) {
            m_ref->Release();
        }
    }

    CUnkHeldRef* m_ref;
};

struct CUnkHeldRows {
    CUnkHeldPtr* m_items;
    int m_count;
    int m_capacity;
    int Count() const { return m_count; }
    const CUnkHeldPtr& operator[](int p_index) const { return m_items[p_index]; }
};

class CUnkNamedList {
public:
    int Unk0x00417d10(const DaviString& p_name);
    int Unk0x00417f00(const DaviString& p_name);

    char m_unk0x00[0x124];
    CUnkHeldRows m_first; // 0x124
    char m_unk0x130[0x144 - 0x130];
    CUnkHeldRows m_second; // 0x144
};

// FUNCTION: KNIGHTRIDER 0x00417d10
int CUnkNamedList::Unk0x00417d10(const DaviString& p_name)
{
    for (int i = 0; i < m_first.Count(); i++) {
        CUnkHeldPtr item = m_first[i];
        int difference;
        {
            DaviString name(item.m_ref->m_object->m_name);
            difference = p_name.CompareNoCase(name);
        }
        if (difference == 0) {
            return item.m_ref->m_object->m_value;
        }
    }
    return 2;
}

// FUNCTION: KNIGHTRIDER 0x00417f00
int CUnkNamedList::Unk0x00417f00(const DaviString& p_name)
{
    for (int i = 0; i < m_second.Count(); i++) {
        CUnkHeldPtr item = m_second[i];
        int difference;
        {
            DaviString name(item.m_ref->m_object->m_name);
            difference = p_name.CompareNoCase(name);
        }
        if (difference == 0) {
            return item.m_ref->m_object->m_value;
        }
    }
    return 0;
}
