// Making a special zone trigger and reading its settings. The class names are the game's (from its RTTI);
// the other names are ours.

#include "app_game_object_dedicated.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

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
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectPlayerTrigger : public CDaviGameObject {};

class CDaviGameObjectPlayerTriggerType {
public:
    CDaviGameObjectPlayerTrigger* Unk0x0052e900(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a,
                                                int p_b);
};

// GLOBAL: KNIGHTRIDER 0x00634d98
// ??_R0?AVCGOSpecialZoneTrigger@@@8

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: release
};

// What a CDaviRCPtr is, written out: the release is a call here, and so is the destructor
// (target_settings.cpp).
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    ~CUnkHullPartPtr();
    void Set(const CUnkHullPartPtr& p_other)
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }

    CUnkOwnCounted* m_object; // 0x00
};

// The list of the game state that a zone empties.
struct CUnkZoneList {
    void Empty()
    {
        for (unsigned int i = 0; i < m_count; i++) {
            m_items[i].Set(CUnkHullPartPtr());
        }
        m_count = 0;
        m_capacity = 0;
    }

    int m_unk0x00;
    CUnkHullPartPtr* m_items; // 0x04
    int m_unk0x08;
    unsigned int m_count;     // 0x0c
    int m_capacity;           // 0x10
};

class CGOSpecialZoneTrigger : public CDaviGameObjectPlayerTrigger {
public:
    char m_unk0x04[0x3c - 0x04];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0x11c - 0x40];
    bool m_enabled; // 0x11c
    char m_unk0x120[0x134 - 0x120];
    int m_kind;                  // 0x134: 1 damages, 2 mesmerizes
    float m_damageSpeed;         // 0x138
    float m_mesmerizationPeriod; // 0x13c
    float m_escapePeriod;        // 0x140
};

class CGOSpecialZoneTriggerType : public CDaviGameObjectPlayerTriggerType {
public:
    CGOSpecialZoneTrigger* Unk0x00426a10(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp: serves the zone too
};

// FUNCTION: KNIGHTRIDER 0x00426a10
CGOSpecialZoneTrigger* CGOSpecialZoneTriggerType::Unk0x00426a10(CDaviRCPtr<CDaviGameState> p_state,
                                                               CDaviIniFile* p_file, int p_a, int p_b)
{
    CGOSpecialZoneTrigger* zone = dynamic_cast<CGOSpecialZoneTrigger*>(
        static_cast<CDaviGameObject*>(Unk0x0052e900(p_state, p_file, p_a, p_b)));
    if (zone) {
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(zone)->Unk0x004b7820(p_state.Get(), zone->m_unk0x3c);
        reinterpret_cast<CUnkZoneList*>(reinterpret_cast<char*>(p_state.Get()) + 0xe0)->Empty();
        CDaviSettingCategory* settings =
            reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("SpecialZoneTrigger");
        zone->m_enabled = settings->Unk0x004dca10("Enabled", "true")->Unk0x004dd850().ToBool();
        DaviString kind = settings->Unk0x004dca10("Class", "none")->Unk0x004dd850();
        if (!strcmpi(kind.Text(), "damage")) {
            zone->m_kind = 1;
        }
        else if (!strcmpi(kind.Text(), "mesmerize")) {
            zone->m_kind = 2;
        }
        zone->m_damageSpeed = settings->Unk0x004dca10("DamageSpeed", "0")->Unk0x004dd850().ToFloat();
        zone->m_mesmerizationPeriod =
            settings->Unk0x004dca10("MesmerizationPeriod", "0")->Unk0x004dd850().ToFloat();
        zone->m_escapePeriod = settings->Unk0x004dca10("MesmerizeEscapePeriod", "0")->Unk0x004dd850().ToFloat();
    }
    return zone;
}
