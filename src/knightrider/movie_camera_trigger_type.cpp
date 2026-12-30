// Making a camera trigger of a movie, reading its settings and keeping hold of it. The class names are the game's
// (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// The setting names, defined in static_names_split.cpp.
extern DaviString g_unk0x00659354;
extern DaviString g_unk0x006591c0;
extern DaviString g_unk0x0065916c;
extern DaviString g_unk0x006591e8;
extern DaviString g_unk0x006590e8;
extern DaviString g_unk0x00659344;
extern DaviString g_unk0x006591b4;
extern DaviString g_unk0x00659330;

// GLOBAL: KNIGHTRIDER 0x00635940
// ??_R0?AVCMovieCameraTrigger@@@8

DaviString Unk0x0048dda0(void* p_node);

struct CUnkTriggerPosition {
    int m_x;
    int m_y;
    int m_z;
};

// What the first argument points to: see object_factory_methods.cpp.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x84 - 0x08];
    CUnkTriggerPosition m_position; // 0x84
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp. The class is written out so
// that the copy is a call everywhere in this file.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CUnkPhantom : public CDaviGameObject {};

class CDaviGameObjectPhantomType {
public:
    CUnkPhantom* Unk0x004baf30(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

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
        // The linker kept one copy of equal copy constructors: the copy goes through that one.
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_user));
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CMovieCameraTrigger : public CDaviGameObject {
public:
    char m_unk0x04[0xe8 - 0x04];
    CUnkTriggerPosition m_position; // 0xe8
    float m_effectTime;             // 0xf4
    int m_effectType;               // 0xf8
    char m_unk0xfc[0x104 - 0xfc];
    float m_gameSpeed; // 0x104
    char m_unk0x108[0x110 - 0x108];
    bool m_leftSide;     // 0x110
    DaviString m_camera; // 0x114
    float m_distance;    // 0x118
    float m_rotation;    // 0x11c
    DaviString m_identifier; // 0x120
};

class CMovieCameraTriggerType : public CDaviGameObjectPhantomType {
public:
    CMovieCameraTrigger* Unk0x00431430(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
    char m_unk0x10[0x34 - 0x10];
    CUnkHolderRow m_triggers; // 0x34
    char m_unk0x40[0x60 - 0x40];
    int m_unk0x60; // 0x60
};

static inline CUnkHolderUser* PropertyOf(CDaviObjectWithRefProp* p_object)
{
    if (!p_object) {
        return 0;
    }
    p_object->Unk0x004da6b0();
    return p_object->m_property;
}

// FUNCTION: KNIGHTRIDER 0x00431430
CMovieCameraTrigger* CMovieCameraTriggerType::Unk0x00431430(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file,
                                                            int p_a, int p_b)
{
    m_unk0x60 = p_a;
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CMovieCameraTrigger* trigger = dynamic_cast<CMovieCameraTrigger*>(
        static_cast<CDaviGameObject*>(Unk0x004baf30(p_state, p_file, p_a, p_b)));
    CDaviSettingCategory* settings =
        reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("MovieCameraTrigger");
    trigger->m_effectType =
        settings->Unk0x004dca10("EffectType", g_unk0x00659354.Text())->Unk0x004dd850().ToInt();
    trigger->m_effectTime =
        settings->Unk0x004dca10("EffectTime", g_unk0x006591c0.Text())->Unk0x004dd850().ToFloat();
    trigger->m_gameSpeed =
        settings->Unk0x004dca10("GameSpeed", g_unk0x0065916c.Text())->Unk0x004dd850().ToFloat();
    trigger->m_leftSide = settings->Unk0x004dca10("Leftside", g_unk0x006591e8.Text())->Unk0x004dd850().ToBool();
    trigger->m_camera = settings->Unk0x004dca10("Camera", g_unk0x006590e8.Text())->Unk0x004dd850();
    trigger->m_distance = settings->Unk0x004dca10("Distance", g_unk0x00659344.Text())->Unk0x004dd850().ToFloat();
    trigger->m_rotation = settings->Unk0x004dca10("Rotation", g_unk0x006591b4.Text())->Unk0x004dd850().ToFloat();
    trigger->m_identifier = settings->Unk0x004dca10("Identifier", g_unk0x00659330.Text())->Unk0x004dd850();
    {
        CUnkHolderRef holder(PropertyOf(reinterpret_cast<CDaviObjectWithRefProp*>(trigger)));
        m_triggers.Add(holder.m_user);
    }
    trigger->m_position = p_state.Get()->m_position;
    return trigger;
}
