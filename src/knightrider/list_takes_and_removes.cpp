// Taking a scene object into a list, taking an action out of one, giving three members a named entry, and a test
// of how near the watched objects are. The names are ours.

#include <string.h>

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065cd78;

class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    void* m_data; // 0x18
};

// A counted pointer to such an object.
class CUnkSceneRef {
public:
    CUnkSceneRef(CUnkSceneObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkSceneRef(const CUnkSceneRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkSceneRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkSceneObject* m_object; // 0x00
};

CUnkSceneRef* MoveRefs(CUnkSceneRef* p_from, CUnkSceneRef* p_end, CUnkSceneRef* p_to); // scene_collect.cpp

struct CUnkSceneRefList {
    __forceinline void Add(const CUnkSceneRef& p_ref)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkSceneRef* items = (CUnkSceneRef*) operator new(capacity * sizeof(CUnkSceneRef));
            MoveRefs(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkSceneRef(p_ref);
        m_count++;
    }

    CUnkSceneRef* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

bool Unk0x00513560(void* p_unk); // state_steps_and_releases.cpp

class CUnkShapeTaker {
public:
    void Unk0x005135a0(CUnkSceneObject* p_object, int p_unused);

    char m_unk0x00[0x14];
    int m_closed; // 0x14
    CUnkSceneRefList* m_shapes; // 0x18
};

// Does not match yet: the original keeps the object in another register.
// FUNCTION: KNIGHTRIDER 0x005135a0
void CUnkShapeTaker::Unk0x005135a0(CUnkSceneObject* p_object, int p_unused)
{
    if (!m_closed && p_object && p_object->IsKindOf(&g_unk0x0065cd78)) {
        CUnkSceneRef shape(p_object);
        if (Unk0x00513560(p_object->m_data)) {
            m_shapes->Add(shape);
        }
    }
}

class CUnkKeyedAction : public CDaviRC {
public:
    DaviString m_name; // 0x08
    int m_key;         // 0x0c
};

class CUnkKeyedActions {
public:
    void Unk0x004c73c0(CDaviRCPtr<CDaviRC> p_action);

    char m_unk0x00[0x1c];
    DaviArray<CDaviRCPtr<CDaviRC> > m_actions; // 0x1c
};

// Takes the action with the same key and name out of the list.
// Does not match yet: the original calls the assignment and the release of the list out of line.
// FUNCTION: KNIGHTRIDER 0x004c73c0
void CUnkKeyedActions::Unk0x004c73c0(CDaviRCPtr<CDaviRC> p_action)
{
    int count = m_actions.Count();
    for (int i = 0; i < count; i++) {
        CUnkKeyedAction* item = static_cast<CUnkKeyedAction*>(m_actions[i].Get());
        CUnkKeyedAction* sought = static_cast<CUnkKeyedAction*>(p_action.Get());
        if (item->m_key == sought->m_key && !_strcmpi(item->m_name.Text(), sought->m_name.Text())) {
            m_actions.Remove(i, 1);
            return;
        }
    }
}

struct CUnkNamedEntry;

class CUnkNamedRow {
public:
    CUnkNamedEntry* Unk0x00487080(const DaviString& p_name); // leaf_methods_three.cpp
};

int Unk0x00484500(); // the application

class CUnkCountedEntry : public CDaviRC {};

class CUnkEntryUser {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(CDaviRCPtr<CUnkCountedEntry> p_entry);

    void Unk0x004a1de0(CDaviSettingInfo* p_setting);

    char m_unk0x04[0x2c - 0x04];
    CDaviRCPtr<CUnkCountedEntry> m_shown;    // 0x2c
    CDaviRCPtr<CUnkCountedEntry> m_selected; // 0x30
    CDaviRCPtr<CUnkCountedEntry> m_default;  // 0x34
};

// Takes the entry that the setting names, for all three members.
// Does not match yet: the original uses one stack slot less.
// FUNCTION: KNIGHTRIDER 0x004a1de0
void CUnkEntryUser::Unk0x004a1de0(CDaviSettingInfo* p_setting)
{
    CUnkNamedRow* row = reinterpret_cast<CUnkNamedRow*>(Unk0x00484500() + 0xf0);
    CDaviRCPtr<CUnkCountedEntry> entry =
        reinterpret_cast<CUnkCountedEntry*>(row->Unk0x00487080(p_setting->Unk0x004dd850()));
    Unk0x14(entry);
    m_shown = entry;
    m_selected = entry;
    m_default = entry;
}

class CUnkHider {
public:
    void Unk0x00425180(int p_state);
};

struct CUnkPoint3 {
    CUnkPoint3() {}
    CUnkPoint3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;

    CUnkPoint3 operator-(const CUnkPoint3& p_other) const
    {
        return CUnkPoint3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }
};

struct CUnkPlaced {
    char m_unk0x00[0x84];
    CUnkPoint3 m_position; // 0x84
};

struct CUnkPlacedHandle {
    CUnkPlaced* Object() const { return m_used ? m_object : 0; }

    char m_unk0x00[0x94];
    bool m_used; // 0x94
    CUnkPlaced* m_object; // 0x98
};

class CUnkNearnessTest {
public:
    void Unk0x00425a90(int p_unused);
    void Unk0x00425b80(int p_unused);

    char m_unk0x00[0x94];
    bool m_used; // 0x94
    CUnkPlaced* m_object; // 0x98
    char m_unk0x9c[0xd4 - 0x9c];
    float m_nearSquared; // 0xd4
    float m_closeSquared; // 0xd8
    char m_unk0xdc[0xf4 - 0xdc];
    CUnkPlacedHandle** m_others; // 0xf4
    int m_count;                 // 0xf8

    CUnkPlaced* Object() const { return m_used ? m_object : 0; }
};

// Changes the state when any of the others is near enough.
// FUNCTION: KNIGHTRIDER 0x00425a90
void CUnkNearnessTest::Unk0x00425a90(int p_unused)
{
    int count = m_count;
    if (!count) {
        return;
    }
    for (int i = 0; i < count; i++) {
        CUnkPoint3 other = m_others[i]->Object()->m_position;
        CUnkPoint3 own = Object()->m_position;
        float z = other.m_z - own.m_z;
        float y = other.m_y - own.m_y;
        float x = other.m_x - own.m_x;
        if (x * x + y * y + z * z < m_nearSquared) {
            reinterpret_cast<CUnkHider*>(this)->Unk0x00425180(2);
            return;
        }
    }
}

// Changes the state when any of the others is far away or very close.
// FUNCTION: KNIGHTRIDER 0x00425b80
void CUnkNearnessTest::Unk0x00425b80(int p_unused)
{
    int count = m_count;
    if (!count) {
        return;
    }
    for (int i = 0; i < count; i++) {
        CUnkPoint3 other = m_others[i]->Object()->m_position;
        CUnkPoint3 own = Object()->m_position;
        float z = other.m_z - own.m_z;
        float y = other.m_y - own.m_y;
        float x = other.m_x - own.m_x;
        float distance = x * x + y * y + z * z;
        if (distance > m_nearSquared || distance < m_closeSquared) {
            reinterpret_cast<CUnkHider*>(this)->Unk0x00425180(3);
            return;
        }
    }
}
