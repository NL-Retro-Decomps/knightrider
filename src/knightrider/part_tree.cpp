// A part joins another part. The Davi names are the game's (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
};

struct CUnkAttachedPtr;
class CDaviGameState;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    CDaviGameState* m_object;
};

class CUnkTarget0x0043b770;
class CUnkTreePart;

template <class T>
class CDaviObjectPtr {
public:
    CDaviObjectPtr<T>& operator=(T* p_object);
};

struct CUnkHolderCount {
    int m_unk0x00;
    int m_count;
};

class CUnkHolderUsed {
public:
    virtual void Unk0x00(int p_flags);
    CUnkHolderCount* m_uses;
};

class CUnkHolderUser : public CDaviRC {
public:
    CUnkTreePart* m_part;
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0();
};

struct CUnkTreeRef {
    CUnkTreePart* Object() const { return m_user->m_part; }
    CUnkTreePart* Get() const { return !m_user ? 0 : Object(); }
    void Set(CUnkTreePart* p_part)
    {
        *reinterpret_cast<CDaviObjectPtr<CUnkTarget0x0043b770>*>(this) =
            reinterpret_cast<CUnkTarget0x0043b770*>(p_part);
    }
    CUnkHolderUser* m_user;
};

struct CUnkHolderRef {
    CUnkHolderRef(CUnkHolderUser* p_user) : m_user(p_user)
    {
        if (p_user) {
            p_user->AddRef();
        }
    }
    ~CUnkHolderRef()
    {
        CUnkHolderUser* user = m_user;
        if (user) {
            CUnkHolderUsed* used = reinterpret_cast<CUnkHolderUsed*>(user->m_part);
            if (used && used->m_uses && used->m_uses->m_count - 1 == 1) {
                used->Unk0x00(used->m_uses->m_count - 1);
            }
        }
        if (m_user) {
            m_user->Release();
        }
    }
    CUnkHolderUser* m_user;
};

struct CUnkTreeRow {
    void Append(const CUnkHolderRef& p_item)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
    CUnkTreeRef* m_items;
    int m_count;
    int m_capacity;
};

class CUnkTreePart {
public:
    void Unk0x004b7d50(CUnkTreePart* p_part);
    CUnkHolderUser* Prop()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_property;
    }
    void Leave()
    {
        CUnkTreePart* old = m_parent.Get();
        if (old) {
            for (int i = 0; i < old->m_parts.m_count; i++) {
                CUnkTreePart* part = old->m_parts.m_items[i].Get();
                if (part == this) {
                    part->m_parent.Set(0);
                    old->m_parts.m_items[i].Set(0);
                    break;
                }
            }
        }
    }
    int m_unk0x00;
    CUnkHolderUser* m_property;
    char m_unk0x08[0x84 - 8];
    CUnkTreeRow m_parts;
    CUnkTreeRef m_parent;
};

// It leaves the part that it was below first.
// FUNCTION: KNIGHTRIDER 0x004b7d50
void CUnkTreePart::Unk0x004b7d50(CUnkTreePart* p_part)
{
    if (p_part) {
        p_part->Leave();
        if (this) {
            m_parts.Append(CUnkHolderRef(p_part->Prop()));
            p_part->m_parent.Set(this);
        }
    }
}
