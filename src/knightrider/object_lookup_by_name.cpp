// Looking a held object up by its name. All names are ours.

#include "davi_rc.h"
#include "davi_string.h"

#include <string.h>

// What can be held: the reference to it counts the holders.
class CUnkNamedHeld {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_prop;    // 0x04
    DaviString m_name;  // 0x08
    int m_value;        // 0x0c
};

struct CUnkHeldCount : public CDaviRC {
    int Count() const { return m_refs; }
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
                int others = static_cast<CUnkHeldCount*>(object->m_prop)->Count() - 1;
                if (others == 1) {
                    object->Delete(others);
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
        if (_strcmpi(p_name.Text(), DaviString(item.m_ref->m_object->m_name).Text()) == 0) {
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
        if (_strcmpi(p_name.Text(), DaviString(item.m_ref->m_object->m_name).Text()) == 0) {
            return item.m_ref->m_object->m_value;
        }
    }
    return 0;
}
