// Making an item and keeping it in a list, and a step that goes to the handler of the current mode. The names are
// ours.

#include <new.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As DaviArray of counted pointers, with everything put in place.
template <class T>
struct CUnkCountedRow {
    void Add(const CDaviRCPtr<T>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<T>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CDaviMenuAnimation : public CDaviRC {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration); // sibling_shapes.cpp

    char m_unk0x08[0x2c - 0x08];
};

class CUnkAnimationList {
public:
    void Unk0x00490b40(DaviString p_name, int p_first, int p_last, float p_duration);

    char m_unk0x00[0x10];
    CUnkCountedRow<CDaviMenuAnimation> m_animations; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00490b40
void CUnkAnimationList::Unk0x00490b40(DaviString p_name, int p_first, int p_last, float p_duration)
{
    CDaviRCPtr<CDaviMenuAnimation> animation = new CDaviMenuAnimation(p_name, p_first, p_last, p_duration);
    m_animations.Add(animation);
}

class CDaviBindedAction : public CDaviRC {
public:
    CDaviBindedAction(); // deleting_destructors.cpp

    DaviString m_name; // 0x08
    int m_key;         // 0x0c
    char m_unk0x10[0x1c - 0x10];
};

class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c72d0(int p_key, const DaviString& p_name);

    char m_unk0x00[0x1c];
    CUnkCountedRow<CDaviBindedAction> m_actions; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004c72d0
CDaviRCPtr<CDaviBindedAction> CUnkActionList::Unk0x004c72d0(int p_key, const DaviString& p_name)
{
    CDaviRCPtr<CDaviBindedAction> action = new CDaviBindedAction;
    action->m_name = p_name;
    action->m_key = p_key;
    m_actions.Add(action);
    return action;
}

struct CUnkTextRecord;

class CUnkRecordKeeper {
public:
    void Unk0x004d3510(const CUnkTextRecord& p_record, int p_unused); // leaf_methods_three.cpp
};

class CUnk0x004d4400 {
public:
    void Unk0x004d4400(int p_unk);
};

class CSndSource3d {
public:
    CSndSource3d(bool p_unk); // sound_sources_and_lookups.cpp

    char m_unk0x00[0x84];
};

// As DaviArray, with everything put in place.
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2cf0(const CUnkTextRecord& p_record, int p_second, bool p_first);

    char m_unk0x00[0x1c];
    CUnkGrownRow<CSndSource3d*> m_sources; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d2cf0
CUnkSourceHandle CUnkSources::Unk0x004d2cf0(const CUnkTextRecord& p_record, int p_second, bool p_first)
{
    int index = m_sources.m_count;
    CSndSource3d* source = new CSndSource3d(p_first);
    reinterpret_cast<CUnkRecordKeeper*>(source)->Unk0x004d3510(p_record, index);
    reinterpret_cast<CUnk0x004d4400*>(source)->Unk0x004d4400(p_second);
    m_sources.Add(source);
    return index;
}

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

struct CUnkStepTime;

class CUnkStillnessWatch {
public:
    void Unk0x0050df40(const CUnkStepTime* p_step); // pair_rows_and_distance.cpp
};

class CUnkRider {
public:
    int Unk0x0050deb0(void* p_unk);
};

struct CUnkMineEvent;

class CUnkMinePart {
public:
    void Unk0x004b7510(CUnkMineEvent* p_event);
};

class CUnkStepped {
public:
    virtual void Unk0x00();
    virtual void Unk0x04(int p_step);
};

struct CUnkPartHolder {
    char m_unk0x00[0x08];
    CUnkMinePart* m_part; // 0x08
};

// The pointer read in two steps, as the two tests of the original need.
struct CUnkPartRef {
    CUnkPartHolder* m_proxy;

    CUnkMinePart* Object() const { return m_proxy->m_part; }
    CUnkMinePart* Get() const { return !m_proxy ? 0 : Object(); }
};

class CHumanVehicleDriver {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c(int p_step);
    virtual void Unk0x40(int p_step);
    virtual void Unk0x44(int p_step);
    virtual void Unk0x48(int p_step);
    virtual void Unk0x4c(int p_step);

    void Unk0x0050ddf0(int p_step);

    char m_unk0x04[0xd8 - 0x04];
    CUnkPartRef m_holder;  // 0xd8
    CUnk0x00530cd0* m_followed; // 0xdc
    int m_mode;                // 0xe0
    char m_unk0xe4[0x104 - 0xe4];
    bool m_manual; // 0x104

private:
    void Unk0x0050e070(int p_unk, float p_value);
};

// Does not match yet: at the end the original keeps the holder in another register.
// FUNCTION: KNIGHTRIDER 0x0050ddf0
void CHumanVehicleDriver::Unk0x0050ddf0(int p_step)
{
    if (m_manual) {
        Unk0x0050e070(p_step, 0.0f);
    }
    else {
        reinterpret_cast<CUnkStillnessWatch*>(this)->Unk0x0050df40(reinterpret_cast<const CUnkStepTime*>(p_step));
        m_mode = reinterpret_cast<CUnkRider*>(this)->Unk0x0050deb0(reinterpret_cast<void*>(p_step));
        switch (m_mode) {
        case 0:
            Unk0x3c(p_step);
            break;
        case 1:
            Unk0x40(p_step);
            break;
        case 2:
            Unk0x44(p_step);
            break;
        case 3:
            Unk0x48(p_step);
            break;
        case 4:
            Unk0x4c(p_step);
            break;
        }
    }
    reinterpret_cast<CUnkStepped*>(m_followed->Unk0x00530cd0())->Unk0x04(p_step);
    if (m_holder.Get()) {
        m_holder.Object()->Unk0x004b7510(reinterpret_cast<CUnkMineEvent*>(p_step));
    }
}
