// Functions that find out what class an object of the scene is of: searching waypoints, telling a vehicle and
// its effects about something, and two menu and state handlers. The class names in the casts are the game's
// (from its RTTI); what is declared of the classes, and all other names, are ours.

#include "ini_file.h"
#include "davi_setting.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>
#include <string.h>

// GLOBAL: KNIGHTRIDER 0x0063ab78
// ??_R0?AVCDaviGameObjectWaypoint@@@8

// GLOBAL: KNIGHTRIDER 0x006343a0
// ??_R0?AVCDGOOverlayElementAnimable@@@8

// GLOBAL: KNIGHTRIDER 0x00634260
// ??_R0?AVCDGOOverlayElement@@@8

// GLOBAL: KNIGHTRIDER 0x00633058
// ??_R0?AVCAppGameStatePlaying@@@8

// GLOBAL: KNIGHTRIDER 0x00633850
// ??_R0?AVCDebugMenuItem@@@8

// GLOBAL: KNIGHTRIDER 0x00633960
// ??_R0?AVCDebugMenuItemToggleList@@@8

// GLOBAL: KNIGHTRIDER 0x0063ef28
// ??_R0?AVCEffect@@@8

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

struct CUnkWaypointHeld {
    int m_unk0x00;
    int m_unk0x04;
    int m_id; // 0x08
};

class CDaviGameObjectWaypoint : public CDaviGameObject {
public:
    bool Unk0x004ab890(int p_unk);

    char m_unk0x04[0x1c - 0x04];
    unsigned int m_unk0x1cBit0 : 1; // 0x1c
    unsigned int m_unk0x1cBit1 : 1;
    unsigned int m_unk0x1cBits2 : 8;
    unsigned int m_unk0x1cBit10 : 1;
    int m_unk0x20; // 0x20
    char m_unk0x24[0x30 - 0x24];
    CUnkWaypointHeld** m_holder; // 0x30
    int m_state;                 // 0x34

    int HeldId() const
    {
        CUnkWaypointHeld* held = *m_holder;
        if (!held) {
            return 0;
        }
        return held->m_id;
    }

    bool Bit1() const { return m_unk0x1cBit1; }
    bool Bit10() const { return m_unk0x1cBit10; }
};

class CUnkWaypointList {
public:
    char m_unk0x00[0x68];
    CDaviGameObjectWaypoint** m_items; // 0x68
    int m_count;                       // 0x6c
};

class CUnkWaypointFinder {
public:
    CDaviGameObjectWaypoint* Unk0x00527f00(CUnkWaypointList* p_list, int p_id);
};

#pragma auto_inline(off)
// Does not match yet: the original takes other registers.
// FUNCTION: KNIGHTRIDER 0x004ab890
bool CDaviGameObjectWaypoint::Unk0x004ab890(int p_unk)
{
    return m_state == 0 || (m_state == 1 && HeldId() == p_unk);
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00526590
CDaviGameObjectWaypoint* Unk0x00526590(CUnkWaypointList* p_list, int p_id)
{
    for (int i = 0; i < p_list->m_count; i++) {
        CDaviGameObjectWaypoint* waypoint = dynamic_cast<CDaviGameObjectWaypoint*>(p_list->m_items[i]);
        if (waypoint && !waypoint->Bit10() && waypoint->m_unk0x20 == p_id && waypoint->Unk0x004ab890(0) &&
            waypoint->Bit1()) {
            return waypoint;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00527f00
CDaviGameObjectWaypoint* CUnkWaypointFinder::Unk0x00527f00(CUnkWaypointList* p_list, int p_id)
{
    for (int i = 0; i < p_list->m_count; i++) {
        CDaviGameObjectWaypoint* waypoint = dynamic_cast<CDaviGameObjectWaypoint*>(p_list->m_items[i]);
        if (waypoint && waypoint->m_unk0x20 == p_id && waypoint->Unk0x004ab890(0)) {
            return waypoint;
        }
    }
    return 0;
}

class CUnk0x004b7eb0 {
public:
    int Unk0x004b7eb0();
};

class CEffect : public CDaviGameObject {
public:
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
    virtual void Unk0x3c();

    void Unk0x004e9050(bool p_on, bool p_children);
    CDaviGameObject* Unk0x004b7e90(int p_index);

    int ChildCount() { return reinterpret_cast<CUnk0x004b7eb0*>(this)->Unk0x004b7eb0(); }

    char m_unk0x04[0xc4 - 0x04];
    bool m_unk0xc4; // 0xc4
};

#pragma auto_inline(off)
// A child of an effect, as far as used here.
struct CUnkEffectChild {
    int m_unk0x00[2];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkEffectChildren {
    char m_unk0x00[0x84];
    CUnkEffectChild** m_items; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x004b7e90
CDaviGameObject* CEffect::Unk0x004b7e90(int p_index)
{
    CUnkEffectChild*& child = reinterpret_cast<CUnkEffectChildren*>(this)->m_items[p_index];
    if (!child) {
        return 0;
    }
    return child->m_object;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004e9050
void CEffect::Unk0x004e9050(bool p_on, bool p_children)
{
    if (m_unk0xc4 != p_on) {
        m_unk0xc4 = p_on;
        Unk0x3c();
    }
    if (p_children) {
        for (int i = 0; i < ChildCount(); i++) {
            CDaviGameObject* child = Unk0x004b7e90(i);
            if (child) {
                CEffect* effect = dynamic_cast<CEffect*>(child);
                if (effect) {
                    effect->Unk0x004e9050(p_on, p_children);
                }
            }
        }
    }
}

class CUnkDialState {
public:
    char m_unk0x00[0x240];
    float m_unk0x240; // 0x240: the speed
};

class CUnkDialBody {
public:
    char m_unk0x00[0x8];
    CUnkDialState* m_unk0x08; // 0x08
};

class CUnkDialChassis {
public:
    char m_unk0x00[0xdc];
    CUnkDialBody* m_unk0xdc; // 0xdc
};

class CPlayerVehicle : public CDaviGameObject {
public:
    void Unk0x00509890(int p_unk, DaviString p_name);

    char m_unk0x04[0x270 - 0x04];
    CUnkDialChassis* m_unk0x270; // 0x270
};

class CUnkTriggerContact {
public:
    char m_unk0x00[0x0c];
    int m_unk0x0c; // 0x0c
    char m_unk0x10[0x30 - 0x10];
    CDaviGameObject* m_unk0x30; // 0x30
};

class CDaviGameObjectDestinationTrigger {
public:
    void Unk0x0052ede0(int p_unk);
    void Unk0x0052eb20(int p_unk);

    char m_unk0x00[0x11c];
    bool m_unk0x11c;                // 0x11c
    CUnkTriggerContact* m_unk0x120; // 0x120
    bool m_unk0x124;                // 0x124
    float m_unk0x128;               // 0x128
};

#pragma auto_inline(off)
// The trigger, as scene_children.cpp names it.
class CDaviGameObjectTrigger {
public:
    void Unk0x0052ea40();
};

// FUNCTION: KNIGHTRIDER 0x0052eb20
void CDaviGameObjectDestinationTrigger::Unk0x0052eb20(int p_unk)
{
    reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_unk));
    if (*reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x110)) {
        float* passed = reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x114);
        *passed += reinterpret_cast<const float*>(p_unk)[1];
        if (*passed > *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x10c)) {
            if (*reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x118)) {
                reinterpret_cast<CDaviGameObjectTrigger*>(this)->Unk0x0052ea40();
            }
            *passed = 0.0f;
            *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x110) = false;
        }
    }
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0052ede0
void CDaviGameObjectDestinationTrigger::Unk0x0052ede0(int p_unk)
{
    Unk0x0052eb20(p_unk);
    if (m_unk0x11c && m_unk0x120 && m_unk0x120->m_unk0x30) {
        CPlayerVehicle* vehicle = dynamic_cast<CPlayerVehicle*>(m_unk0x120->m_unk0x30);
        if (vehicle) {
            if (static_cast<float>(fabs(vehicle->m_unk0x270->m_unk0xdc->m_unk0x08->m_unk0x240 * 3.6f)) <
                m_unk0x128) {
                m_unk0x124 = true;
            }
            else {
                m_unk0x124 = false;
            }
        }
    }
}

extern DaviString g_unk0x0065bc78;

CDaviGameObject* Unk0x004bb470(int p_unk);

class CUnk0x0050d4c0 {
public:
    int Unk0x0050d4c0();
};

class CUnk0x0050d4d0 {
public:
    void* Unk0x0050d4d0();
};

class CVehicleDetectionPhantomObject {
public:
    void Unk0x0050d440(CUnkTriggerContact* p_contact, int p_unk);

    char m_unk0x00[0xf0];
    DaviString m_unk0xf0; // 0xf0
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004bb470
CDaviGameObject* Unk0x004bb470(int p_unk)
{
    CDaviGameObject* result = 0;
    if (p_unk) {
        void* p_first = *(void**)((char*)p_unk + 0xa4);
        if (p_first) {
            result = static_cast<CDaviGameObject*>(*(void**)((char*)p_first + 0x30));
        }
    }
    return result;
}

// FUNCTION: KNIGHTRIDER 0x00509890
void CPlayerVehicle::Unk0x00509890(int p_unk, DaviString p_name)
{
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x318) = true;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x31c) = p_unk;
    *reinterpret_cast<DaviString*>(reinterpret_cast<char*>(this) + 0x320) = p_name;
}
#pragma auto_inline(on)

// Does not match yet: the registers of the name comparison differ.
// FUNCTION: KNIGHTRIDER 0x0050d440
void CVehicleDetectionPhantomObject::Unk0x0050d440(CUnkTriggerContact* p_contact, int p_unk)
{
    if (p_contact) {
        CDaviGameObject* object = Unk0x004bb470(p_contact->m_unk0x0c);
        CPlayerVehicle* vehicle = dynamic_cast<CPlayerVehicle*>(object);
        if (vehicle && _strcmpi(m_unk0xf0.Text(), g_unk0x0065bc78.Text())) {
            vehicle->Unk0x00509890(reinterpret_cast<CUnk0x0050d4c0*>(this)->Unk0x0050d4c0(),
                *static_cast<DaviString*>(reinterpret_cast<CUnk0x0050d4d0*>(this)->Unk0x0050d4d0()));
        }
    }
}

// One step of an animation and the list of them, as far as used here.
struct CUnkAnimationKey {
    char m_unk0x00[0x24];
    float m_start; // 0x24
    float m_end;   // 0x28
};

class CUnkAnimationTrack : public CDaviRC {
public:
    char m_unk0x08[0xc];
    int m_count; // 0x14
};

class CDGOOverlayElementAnimable : public CDaviGameObject {
public:
    void Unk0x00552a50();

    CDaviRCPtr<CUnkAnimationTrack>& Track()
    {
        return *reinterpret_cast<CDaviRCPtr<CUnkAnimationTrack>*>(reinterpret_cast<char*>(this) + 0xc4);
    }

    float& Time(int p_offset) { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + p_offset); }
};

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

class CDGOOverlayElement : public CDaviGameObject {};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnkAnimationReader {
public:
    void Unk0x004a1230(CDaviIniFile* p_file); // object_factory_methods.cpp
};

class CDGOOverlayElementAnimableText {
public:
    void Unk0x004a1650(CDaviIniFile* p_file); // object_factory_methods.cpp
};

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp

class CDGOOverlayElementAnimableType {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual CDaviGameObject* MakeObject(const DaviString* p_name); // vtable+0x38
    int Number() const { return m_number; }

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c

    CDGOOverlayElementAnimable* Unk0x00552990(const CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second,
        int p_last);
    CDaviGameObject* Unk0x00552be0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_last);
};

#pragma auto_inline(off)
// Takes the start and the length of the first step. The index lookup is the folded copy of CDaviIniFile::Section.
// FUNCTION: KNIGHTRIDER 0x00552a50
void CDGOOverlayElementAnimable::Unk0x00552a50()
{
    CDaviRCPtr<CUnkAnimationTrack> track = Track();
    if (!track.Get()) {
        return;
    }
    if (track->m_count < 1) {
        return;
    }
    CUnkAnimationKey* key =
        reinterpret_cast<CUnkAnimationKey*>(reinterpret_cast<const CDaviIniFile*>(track.Get())->Section(0));
    float start = key->m_start;
    Time(0xe0) = start;
    Time(0xe4) = key->m_end - start;
}

// FUNCTION: KNIGHTRIDER 0x00552be0
CDaviGameObject* CDGOOverlayElementAnimableType::Unk0x00552be0(CDaviRCPtr<CDaviGameState> p_state, int p_first,
    int p_second, int p_last)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CDGOOverlayElement* element = dynamic_cast<CDGOOverlayElement*>(MakeObject(&name));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(element)->Unk0x004b7820(p_state.Get(), 0);
    reinterpret_cast<CUnkAnimationReader*>(element)->Unk0x004a1230(reinterpret_cast<CDaviIniFile*>(p_first));
    reinterpret_cast<CDGOOverlayElementAnimableText*>(element)->Unk0x004a1650(reinterpret_cast<CDaviIniFile*>(p_first));
    return element;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00552990
CDGOOverlayElementAnimable* CDGOOverlayElementAnimableType::Unk0x00552990(
    const CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_last)
{
    CDGOOverlayElementAnimable* element =
        dynamic_cast<CDGOOverlayElementAnimable*>(Unk0x00552be0(p_state, p_first, p_second, p_last));
    element->Unk0x00552a50();
    return element;
}
