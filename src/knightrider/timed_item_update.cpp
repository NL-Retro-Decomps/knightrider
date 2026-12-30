// The remaining time of the listed items is counted down. The names are ours.

// the releases inside the search are calls
#pragma inline_depth(3)

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTimes {
    CUnkTimes(float p_from, float p_left) : m_from(p_from), m_left(p_left) {}

    float m_from;
    float m_left;
};

// What is found by its number, as far as this function shows it. It stands in for the class whose pointer copy the
// original shares.
class CDaviGameState : public CDaviRC {
public:
    CDaviGameState() : m_times(0.0f, 0.0f) {}

    char m_unk0x08[0x10 - 8];
    CUnkTimes m_times; // 0x10
    char m_unk0x18[4];
    DaviString m_name; // 0x1c
    char m_unk0x20[0x68 - 0x20];
    bool m_changed; // 0x68
    char m_unk0x69[3];
    int m_number; // 0x6c
};

// The copy is a function of its own here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_unk); // leaf_methods_three.cpp
};

// The search holds what it found in a pointer whose destructor is that of another type's pointer.
class CFixedProperty : public CDaviRC {
public:
    int m_number;
};

template <>
CDaviRCPtr<CFixedProperty>::~CDaviRCPtr();

// The pointer lets go of what it holds; the object's Release is a call from here.
static inline void LetGo(CFixedProperty* p_object)
{
    if (p_object) {
        p_object->Release();
    }
}

template <>
inline void CDaviRCPtr<CFixedProperty>::operator=(const CDaviRCPtr<CFixedProperty>& p_other)
{
    if (p_other.m_object) {
        p_other.m_object->AddRef();
    }
    LetGo(m_object);
    m_object = p_other.m_object;
}

class CUnkTimedList {
public:
    void Unk0x0048c3d0(int p_time);

    CDaviRCPtr<CDaviGameState> Find(int p_number) const
    {
        CDaviRCPtr<CFixedProperty> found;
        int count = m_itemCount;
        for (int i = 0; i < count; i++) {
            if (m_items[i]->m_number == p_number) {
                found = reinterpret_cast<const CDaviRCPtr<CFixedProperty>&>(m_items[i]);
            }
        }
        return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(found);
    }

    char m_unk0x00[0x0c];
    CDaviRCPtr<CDaviGameState>* m_items; // 0x0c
    int m_itemCount;                     // 0x10
    char m_unk0x14[0x88 - 0x14];
    float m_rate; // 0x88
    char m_unk0x8c[0x9c - 0x8c];
    int* m_numbers;    // 0x9c
    int m_numberCount; // 0xa0
};

// Does not match yet: the times are copied and compared through other registers and stack slots.
// FUNCTION: KNIGHTRIDER 0x0048c3d0
void CUnkTimedList::Unk0x0048c3d0(int p_time)
{
    if (p_time) {
        float passed = p_time * m_rate;
        for (int i = 0; i < m_numberCount; i++) {
            CDaviRCPtr<CDaviGameState> item = Find(m_numbers[i]);
            CUnkTimes times = item->m_times;
            times.m_left -= passed;
            if (!(times.m_from == item->m_times.m_from && times.m_left == item->m_times.m_left)) {
                item->m_times = times;
                item->m_changed = true;
                reinterpret_cast<CUnkCallee0x00488630*>(item.Get())->Unk0x00488630(&item->m_name);
            }
        }
    }
}
