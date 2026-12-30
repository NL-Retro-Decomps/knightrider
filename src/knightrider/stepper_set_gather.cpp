// The wheel groups that need a step are gathered again. The names are ours, except CDaviRC.

#include "davi_array.h"
#include "davi_rc.h"

// As in davi_rc_ptr.h, but the copy is always put in place.
template <class T>
class CDaviRCPtr {
public:
    __forceinline CDaviRCPtr(const CDaviRCPtr<T>& p_other) : m_object(p_other.m_object)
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

    T* Get() const { return m_object; }

    T* m_object;
};

class CFixedProperty : public CDaviRC {
};

typedef CDaviRCPtr<CFixedProperty> CUnkStepperPointer;

void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

class CUnkWheelGroups {
public:
    int Unk0x004c6070();
    int Unk0x004c60a0();
};

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CUnkStepperPointer>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

struct CUnkGatheredRow : public DaviArray<CUnkStepperPointer> {
    void Empty()
    {
        Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items),
                      reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count));
        m_count = 0;
    }
};

class CUnkStepperSet {
public:
    void Unk0x004c6dc0();

    char m_unk0x00[0x1c];
    DaviArray<CUnkStepperPointer> m_all; // 0x1c
    char m_unk0x28[0x3c - 0x28];
    CUnkGatheredRow m_active; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004c6dc0
void CUnkStepperSet::Unk0x004c6dc0()
{
    m_active.Empty();
    int count = m_all.Count();
    for (int i = 0; i < count; i++) {
        if (static_cast<char>(reinterpret_cast<CUnkWheelGroups*>(m_all[i].Get())->Unk0x004c6070())
            || static_cast<char>(reinterpret_cast<CUnkWheelGroups*>(m_all[i].Get())->Unk0x004c60a0())) {
            m_active.Add(m_all[i]);
        }
    }
}
