// Methods of a hundred bytes or so that make a few calls in a row. CMenuState, CAppGameStateGame,
// CAppGameStatePlaying, CDebugMenuItem, CDebugMenuItemToggleList, CDaviGameState, CEffectEventTranslationList and
// CBaseCreator are the game's names (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

int Unk0x00484500(); // the application

class CUnkHeld : public CDaviRC {
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp
};

struct CUnkScene {
    char m_unk0x00[0x3ac];
    int* m_mode; // 0x3ac
};

struct CUnkStateRequest {
    float m_time; // 0x00
    char m_unk0x04[4];
    CUnkScene* m_scene; // 0x08
};

class CMenuState : public CUnkHeld {
public:
    CMenuState(int p_first, int p_second); // deleting_destructors2.cpp

    char m_unk0x08[0x68 - 0x08];
};

class CUnkDefaulted {
public:
    void Unk0x00414600(int p_value, int p_unk);

    char m_unk0x00[0x2c];
    CDaviRCPtr<CMenuState> m_menu; // 0x2c
};

inline int MenuKind(int p_unk)
{
    switch (p_unk) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return 0;
    }
}

inline CMenuState* NewMenu(CUnkScene* p_scene, int p_kind)
{
    return new CMenuState(p_kind, reinterpret_cast<int>(p_scene->m_mode));
}

// Does not match yet: the original swaps esi and edi.
// FUNCTION: KNIGHTRIDER 0x00414600
void CUnkDefaulted::Unk0x00414600(int p_value, int p_unk)
{
    int kind = MenuKind(p_unk);
    m_menu = NewMenu(reinterpret_cast<CUnkStateRequest*>(p_value)->m_scene, kind);
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
        10, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_menu)->Unk0x004a6b10()));
}

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_value); // menu_sound_settings.cpp
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CDaviGameState : public CUnkHeld {
};

class CAppGameStatePlaying : public CDaviGameState {
public:
    char m_unk0x08[0x38 - 0x08];
    bool m_unk0x38;
};

class CUnkStateOwner418300 {
private:
    CDaviRCPtr<CDaviGameState> Shown() const { return m_shown; }
    void SetSince(float p_time) { m_since = p_time; }
    void Unk0x00418380(void* p_unk);

    char m_unk0x00[8];
    CDaviRCPtr<CDaviGameState> m_shown; // 0x08
    char m_unk0x0c[0x3c - 0x0c];
    float m_since; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00418380
void CUnkStateOwner418300::Unk0x00418380(void* p_unk)
{
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, 0);
    // STRING: KNIGHTRIDER 0x006330dc
    g_unk0x0065b5f4->Unk0x004d29f0("DIM_ON_SPEECH", 100);
    SetSince(static_cast<CUnkStateRequest*>(p_unk)->m_time);
    CAppGameStatePlaying* playing = dynamic_cast<CAppGameStatePlaying*>(Shown().Get());
    playing->m_unk0x38 = true;
}

class CDebugMenuItem {
public:
    virtual ~CDebugMenuItem();
};

class CDebugMenuItemToggleList : public CDebugMenuItem {
};

class CUnkChoice {
public:
    DaviString Unk0x004211d0(); // leaf_methods_eight.cpp
};

inline CUnkChoice* ChoiceOf(CDebugMenuItem* p_item)
{
    CDebugMenuItemToggleList* list = dynamic_cast<CDebugMenuItemToggleList*>(p_item);
    return reinterpret_cast<CUnkChoice*>(list);
}

class CUnkNamedList {
public:
    int Unk0x00417d10(const DaviString& p_name); // object_lookup_by_name.cpp
    int Unk0x00417f00(const DaviString& p_name);
    int Unk0x004efbb0(struct CUnkPairSection* p_section, int p_unk); // named_pairs_adding.cpp
};

struct CUnkPlaceRequest;

class CUnkPlaceSaver {
public:
    void Unk0x00417c80(const CUnkPlaceRequest* p_request);

    CUnkNamedList* Lists() { return reinterpret_cast<CUnkNamedList*>(this); }

    char m_unk0x00[0x11c];
    CDebugMenuItem* m_firstItem; // 0x11c
    int m_first;                 // 0x120
    char m_unk0x124[0x13c - 0x124];
    CDebugMenuItem* m_secondItem; // 0x13c
    int m_second;                 // 0x140
};

// FUNCTION: KNIGHTRIDER 0x00417c80
void CUnkPlaceSaver::Unk0x00417c80(const CUnkPlaceRequest* p_request)
{
    m_first = Lists()->Unk0x00417d10(ChoiceOf(m_firstItem)->Unk0x004211d0());
    m_second = Lists()->Unk0x00417f00(ChoiceOf(m_secondItem)->Unk0x004211d0());
}

class CUnk0x004308f0 {
public:
    void Unk0x004308f0(int p_value); // leaf_methods_lookups.cpp
};

struct CUnkModeOwner {
    char m_unk0x00[0x30];
    CUnk0x004308f0* m_vehicle; // 0x30
    char m_unk0x34[0x130 - 0x34];
    int m_step; // 0x130
};

extern const float g_unk0x0060f548;

class CUnkModes {
public:
    void Unk0x004293d0(int p_first, int p_second);
    void Unk0x00428bf0();

    char m_unk0x00[0x88];
    float m_limit;   // 0x88
    int m_firstStep; // 0x8c
    char m_unk0x90[0x9c - 0x90];
    CUnkModeOwner* m_owner; // 0x9c
    int m_mode;             // 0xa0
    char m_unk0xa4[0xbc - 0xa4];
    int m_unk0xbc;
    bool m_unk0xc0;
    bool m_unk0xc1;
    float m_elapsed; // 0xc4
    int m_unk0xc8;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00428bf0
void CUnkModes::Unk0x00428bf0()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004293d0
void CUnkModes::Unk0x004293d0(int p_first, int p_second)
{
    if (m_elapsed < g_unk0x0060f548) {
        m_elapsed += *reinterpret_cast<float*>(p_first);
    }
    CUnkModeOwner* owner = m_owner;
    CUnk0x004308f0* vehicle = owner->m_vehicle;
    int mode = *reinterpret_cast<int*>(reinterpret_cast<char*>(vehicle) + 0x560);
    if (mode && m_elapsed > m_limit && owner->m_step >= m_firstStep) {
        m_mode = mode;
        vehicle->Unk0x004308f0(mode);
        Unk0x00428bf0();
        m_unk0xbc = 0;
        m_unk0xc8 = 0;
        m_unk0xc0 = false;
        m_unk0xc1 = false;
    }
}

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0();
};

struct CUnkApplicationSlots {
    // clang-format off
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51();
    // clang-format on
    virtual DaviString Path(const DaviString& p_name, const DaviString& p_folder); // vtable+0xd0

    DaviString SettingsPath(const DaviString& p_folder)
    {
        DaviString path = Path(m_settings, p_folder);
        return path;
    }

    char m_unk0x04[0xd8 - 0x04];
    DaviString m_settings; // 0xd8
};

// The file of the application's settings.
// FUNCTION: KNIGHTRIDER 0x00483ec0
CDaviSettingList* CUnk0x00483ec0::Unk0x00483ec0()
{
    // STRING: KNIGHTRIDER 0x006384e4
    DaviString path = reinterpret_cast<CUnkApplicationSlots*>(this)->SettingsPath("root");
    return reinterpret_cast<CDaviSettingList*>(CDaviIniFileSystem::OpenDefaultRaw(path));
}

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065ce30; // leaf_methods_eleven.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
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
};

inline CUnkNiObject* Cast(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    if (!p_object) {
        return 0;
    }
    return p_object->IsKindOf(p_rtti) ? p_object : 0;
}

class CUnkTagged : public CUnkNiObject {
public:
    char m_unk0x04[0x0c];
    CUnkTagged* m_parent; // 0x10
    const char* m_tag;    // 0x14
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0();
};

// The tag of the closest object of one type, from a node upwards.
// Does not match yet: the original tests the cast object once more.
// FUNCTION: KNIGHTRIDER 0x0048df10
DaviString Unk0x0048df10(void* p_from)
{
    for (CUnkTagged* node =
             reinterpret_cast<CUnkTagged*>(static_cast<CUnk0x00530cd0*>(p_from)->Unk0x00530cd0());
         node; node = node->m_parent) {
        CUnkTagged* tagged = static_cast<CUnkTagged*>(Cast(&g_unk0x0065ce30, node));
        if (tagged) {
            return tagged->m_tag;
        }
    }
    return DaviString();
}

class CUnkDevice {
public:
    virtual ~CUnkDevice();
    virtual void Unk0x04();
    virtual void Unk0x08();
};

class CDaviInputDevice;

// VTABLE: KNIGHTRIDER 0x00613478
// class CBaseCreator<CDaviInputDevice>

template <class T>
class CBaseCreator {
public:
    virtual T* Unk0x00() = 0;
    ~CBaseCreator() {}

    DaviString m_name; // 0x04
};

struct CUnkCreatorEntry {
    short m_key;            // 0x00
    CBaseCreator<CDaviInputDevice>* m_creator; // 0x04
};

class CUnk0x004c6ce0 {
public:
    void Unk0x004c6bb0();

    int m_unk0x00;
    DaviArray<CUnkCreatorEntry> m_creators; // 0x04
    DaviArray<CUnkDevice*> m_devices;       // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004c6bb0
void CUnk0x004c6ce0::Unk0x004c6bb0()
{
    int count = m_devices.Count();
    int i;
    for (i = 0; i < count; i++) {
        if (m_devices[i]) {
            m_devices[i]->Unk0x08();
            delete m_devices[i];
        }
    }
    m_devices.Clear(false);
    count = m_creators.Count();
    for (i = 0; i < count; i++) {
        delete m_creators[i].m_creator;
        m_creators[i].m_creator = 0;
        m_creators[i].m_key = 0;
    }
    m_creators.Clear(false);
}

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder);
};

class CUnkSoundGroups {
public:
    void Unk0x004d3140(CDaviSettingList* p_file); // sound_groups.cpp
};

class CUnk0x004d31d0 {
public:
    void Unk0x004d31d0(int p_first, int p_second);
};

// FUNCTION: KNIGHTRIDER 0x004d31d0
void CUnk0x004d31d0::Unk0x004d31d0(int p_first, int p_second)
{
    DaviString path;
    path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
               ->Unk0x004844c0(*reinterpret_cast<DaviString*>(p_first), *reinterpret_cast<DaviString*>(p_second));
    CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::OpenDefault(path);
    reinterpret_cast<CUnkSoundGroups*>(this)->Unk0x004d3140(reinterpret_cast<CDaviSettingList*>(file.Get()));
}

class CUnkBankUser {
public:
    void Unk0x004d36e0(); // tiny_methods2.cpp
};

struct CUnkSoundBankShape {
    char m_unk0x00[0x1c];
    void** m_sounds; // 0x1c

    void* Sound(int p_index) const { return m_sounds[p_index]; }
};

#define SOUND(index) reinterpret_cast<CUnkSoundBankShape*>(g_unk0x0065b5f4)->Sound(index)

#pragma auto_inline(off)
bool Unk0x0054d990();

// FUNCTION: KNIGHTRIDER 0x00432a30
bool Unk0x00432a30()
{
    return Unk0x0054d990();
}
#pragma auto_inline(on)

class CUnkListedEntry {
public:
    void Unk0x004e8a70();
    void Play()
    {
        if (!Unk0x00432a30()) {
            static_cast<CUnkBankUser*>(SOUND(m_sound))->Unk0x004d36e0();
        }
    }

    int m_unk0x00;
    int m_sound; // 0x04
    int m_kind;  // 0x08
};

// Does not match yet: the original does not share the call between the three cases.
// FUNCTION: KNIGHTRIDER 0x004e8a70
void CUnkListedEntry::Unk0x004e8a70()
{
    switch (m_kind) {
    case 2:
        Play();
        break;
    case 1:
        Play();
        break;
    case 0:
        Play();
        break;
    }
}

struct CUnkKeys {
    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

struct CUnkKeyCursor {
    char m_unk0x00[0x08];
    CUnkKeys* m_keys; // 0x08
    short m_index;    // 0x0c
    short m_next;     // 0x0e
    float m_blend;    // 0x10

    float Value() const
    {
        const CUnkKeys* keys = m_keys;
        if (m_next < 0) {
            return keys->m_values[m_index];
        }
        const float* from = &keys->m_values[m_index];
        return (keys->m_values[m_next] - *from) * m_blend + *from;
    }
};

struct CUnkCoronaShape {
    char m_unk0x00[0x16c];
    bool m_shown; // 0x16c
};

struct CUnkCoronaObject {
    char m_unk0x00[0xc4];
    CUnkCoronaShape* m_shape; // 0xc4
};

struct CUnkCoronaHolder {
    char m_unk0x00[8];
    CUnkCoronaObject* m_object; // 0x08

    bool HasObject() const { return m_object != 0; }
};

class CUnkCoronaEffect {
public:
    void Unk0x004eae50();

    char m_unk0x00[0xd4];
    CUnkKeyCursor* m_cursor;    // 0xd4
    CUnkCoronaHolder* m_corona; // 0xd8
};

// Does not match yet: the original reads the object of the corona twice.
// FUNCTION: KNIGHTRIDER 0x004eae50
void CUnkCoronaEffect::Unk0x004eae50()
{
    if (m_corona && m_corona->HasObject()) {
        CUnkCoronaShape* shape = m_corona->m_object->m_shape;
        if (shape && m_cursor) {
            shape->m_shown = m_cursor->Value() > 0.5f ? 1 : 0;
        }
    }
}

struct CUnkPairSection {
    int m_unk0x00;
    void** m_items; // 0x04
    int m_count;    // 0x08
};

// VTABLE: KNIGHTRIDER 0x0061449c
class CEffectEventTranslationList : public CDaviRC {
public:
    DaviArray<void*> m_entries; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004efd10
int Unk0x004efd10(void* p_properties, CDaviSettingCategory* p_category, void* p_unk)
{
    CDaviRCPtr<CEffectEventTranslationList>& list =
        *static_cast<CDaviRCPtr<CEffectEventTranslationList>*>(p_properties);
    CUnkPairSection* section = reinterpret_cast<CUnkPairSection*>(p_category);
    if (section->m_count) {
        if (!list.Get()) {
            list = new CEffectEventTranslationList;
        }
        return reinterpret_cast<CUnkNamedList*>(list.Get())->Unk0x004efbb0(section, reinterpret_cast<int>(p_unk));
    }
    return 0;
}
