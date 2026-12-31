// Adding to a row of attached objects. All names are ours.

#include "davi_array.h"

// The copy of a counted pointer, which the program folded into one function (0x004b4340).
class CDaviGameState;
template <class T>
class CDaviRCPtr {
public:
    CDaviRCPtr(const CDaviRCPtr<T>& p_other);

    T* m_object;
};

struct CUnkHolderCount {
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkHolder {
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkHolderCount* m_unk0x04;        // 0x04
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;           // 0x04
    CUnkHolder* m_holder; // 0x08
};

struct CUnkAttachedPtr {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

// The row as in davi_array.h, all of it put in place here.
class CUnkAttachedRow {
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
        CUnkAttachedPtr* items = (CUnkAttachedPtr*) operator new(p_capacity * sizeof(CUnkAttachedPtr));
        CUnkAttachedPtr* to = items;
        CUnkAttachedPtr* end = m_items + m_count;
        for (CUnkAttachedPtr* from = m_items; from != end; from++) {
            new (to) CDaviRCPtr<CDaviGameState>(*reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(from));
            DestroyItem(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }
    __forceinline void Add(const CUnkAttachedPtr& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkAttachedPtr(p_item);
        m_count++;
    }

    CUnkAttachedPtr* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkAttachmentOwner {
public:
    void Unk0x00423e00(CUnkAttachedPtr p_attached);

    char m_unk0x00[0xc8];
    CUnkAttachedRow m_attached; // 0xc8
};

#pragma inline_depth(2)
// FUNCTION: KNIGHTRIDER 0x00423e00
void CUnkAttachmentOwner::Unk0x00423e00(CUnkAttachedPtr p_attached)
{
    m_attached.Add(p_attached);
}
