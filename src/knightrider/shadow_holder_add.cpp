// Adding to the holders of the shadows of an object. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkHolderCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkHolderUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkHolderCount* m_uses; // 0x04
};

class CUnkHolderUser : public CDaviRC {
public:
    CUnkHolderUsed* m_used; // 0x08
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    int m_unk0x00;
    CUnkHolderUser* m_property; // 0x04
};

CDaviRCPtr<CDaviRC>* Unk0x0043c720(
    CDaviRCPtr<CDaviRC>* p_from, CDaviRCPtr<CDaviRC>* p_end, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_three.cpp

struct CUnkHolderRef {
    CUnkHolderRef(CUnkHolderUser* p_user) : m_user(p_user) {}
    ~CUnkHolderRef()
    {
        CUnkHolderUser* user = m_user.Get();
        if (user && user->m_used && user->m_used->m_uses && user->m_used->m_uses->m_count - 1 == 1) {
            user->m_used->Unk0x00(user->m_used->m_uses->m_count - 1);
        }
    }

    CDaviRCPtr<CUnkHolderUser> m_user;
};

// As DaviArray, with everything put in place.
struct CUnkHolderRow {
    void Add(const CDaviRCPtr<CUnkHolderUser>& p_user)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x0043c720(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CUnkHolderUser>(p_user);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CUnkHolderSet {
public:
    void Unk0x004ab6a0(CDaviObjectWithRefProp* p_object);

    char m_unk0x00[0x30];
    CUnkHolderRow m_holders; // 0x30
};

static inline CUnkHolderUser* PropertyOf(CDaviObjectWithRefProp* p_object)
{
    if (!p_object) {
        return 0;
    }
    p_object->Unk0x004da6b0();
    return p_object->m_property;
}

// FUNCTION: KNIGHTRIDER 0x004ab6a0
void CUnkHolderSet::Unk0x004ab6a0(CDaviObjectWithRefProp* p_object)
{
    CUnkHolderRef holder(PropertyOf(p_object));
    m_holders.Add(holder.m_user);
}
