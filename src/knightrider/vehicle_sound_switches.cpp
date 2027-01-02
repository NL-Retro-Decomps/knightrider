// The sounds of a vehicle are switched on and off, and a few other short methods of the game's side. CAudibleVehicle,
// CAudibleVehicleEngine and CAudibleVehicleEngineOnFire are the game's names (from its RTTI) and are not declared
// here; the names below are ours.

#include "checked_list.h"
#include "davi_string.h"

#include <math.h>

#include "davi_array.h"

#pragma auto_inline(off)

class CUnkBankUser {
public:
    bool Unk0x004d3700(); // tiny_methods2.cpp
};

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk);
    void Unk0x004d3680(bool p_unk);
    void Unk0x004d36b0();
};

struct CUnkPlayedSounds {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

inline CUnkPlayedSounds* Bank()
{
    return reinterpret_cast<CUnkPlayedSounds*>(g_unk0x0065b5f4);
}

class CUnkHornedVehicle {
public:
    void Unk0x004fcf50(bool p_on);
    void Unk0x004fcfb0(bool p_on);

    char m_unk0x00[0x20];
    bool m_first;  // 0x20
    bool m_second; // 0x21
    bool m_shown;  // 0x22
    char m_unk0x23;
    int m_firstSound;  // 0x24
    int m_secondSound; // 0x28
    char m_unk0x2c[0x19d - 0x2c];
    bool m_heard; // 0x19d
};

// FUNCTION: KNIGHTRIDER 0x004fcf50
void CUnkHornedVehicle::Unk0x004fcf50(bool p_on)
{
    m_first = p_on;
    if (m_heard) {
        if (m_firstSound != -1 && p_on == true) {
            Bank()->m_sounds[m_firstSound]->Unk0x004d3680(1);
        }
        else {
            Bank()->m_sounds[m_firstSound]->Unk0x004d36b0();
        }
    }
    m_shown = p_on;
}

// FUNCTION: KNIGHTRIDER 0x004fcfb0
void CUnkHornedVehicle::Unk0x004fcfb0(bool p_on)
{
    m_second = p_on;
    if (m_heard) {
        if (m_secondSound != -1 && p_on == true) {
            Bank()->m_sounds[m_secondSound]->Unk0x004d3680(1);
        }
        else {
            Bank()->m_sounds[m_secondSound]->Unk0x004d36b0();
        }
    }
    m_unk0x23 = p_on;
}

struct CUnkSoundChoice {
    int m_sound;
    int m_unk0x04;
    int m_unk0x08;
};

class CUnkEngineFire {
public:
    void Unk0x004feb90(bool p_unk);
    void Unk0x004fed00(bool p_on);

    char m_unk0x00[0x14];
    CUnkSoundChoice* m_choices; // 0x14
    char m_unk0x18[8];
    int m_choice; // 0x20
    char m_unk0x24[4];
    bool m_on; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004feb90
void CUnkEngineFire::Unk0x004feb90(bool p_unk)
{
    if (m_on && m_choice != -1) {
        Bank()->m_sounds[m_choices[m_choice].m_sound]->Unk0x004d3680(1);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fed00
void CUnkEngineFire::Unk0x004fed00(bool p_on)
{
    if (m_on && !p_on && m_choice != -1) {
        int sound = m_choices[m_choice].m_sound;
        if (sound != -1) {
            Bank()->m_sounds[sound]->Unk0x004d36b0();
        }
    }
}

class CUnkOneSound {
public:
    void Unk0x004ff1d0(bool p_on);

    int m_unk0x00;
    int m_sound; // 0x04
    bool m_used; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004ff1d0
void CUnkOneSound::Unk0x004ff1d0(bool p_on)
{
    if (m_used && !p_on) {
        Bank()->m_sounds[m_sound]->Unk0x004d36b0();
    }
}

class CUnkEnginePart {
public:
    void Unk0x004fee60();
    CUnkFormSound* Sound() const { return Bank()->m_sounds[m_sound]; }

    char m_unk0x00[0x14];
    int m_sound; // 0x14
    bool m_used; // 0x18
    char m_unk0x19[0x48 - 0x19];
};

class CUnk0x004ff340 {
public:
    void Unk0x004ff340(); // in leaf_methods_vehicles.cpp
};

class CUnkVehicleSounds {
public:
    void Unk0x004fd080();
    void Unk0x004fd0c0();
    void Unk0x004fd100();

    int m_unk0x00;
    bool m_active; // 0x04
    char m_unk0x05[0x12c - 5];
    CUnkEnginePart m_engine; // 0x12c
    CUnk0x004ff340 m_siren; // 0x174
    char m_unk0x175[0x198 - 0x175];
    bool m_heard;    // 0x198
    bool m_muted;    // 0x199
    bool m_quiet;    // 0x19a
    char m_unk0x19b[0x1a0 - 0x19b];
    bool m_hasEngine; // 0x1a0
    char m_unk0x1a1[2];
    bool m_hasSiren; // 0x1a3
};

// FUNCTION: KNIGHTRIDER 0x004fee60
void CUnkEnginePart::Unk0x004fee60()
{
    if (m_used) {
        if (reinterpret_cast<CUnkBankUser*>(Sound())->Unk0x004d3700()) {
            Sound()->Unk0x004d36b0();
        }
        Sound()->Unk0x004d3680(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x004fd080
void CUnkVehicleSounds::Unk0x004fd080()
{
    if (m_active && m_heard && !m_muted && m_hasEngine) {
        m_engine.Unk0x004fee60();
    }
}

// FUNCTION: KNIGHTRIDER 0x004fd0c0
void CUnkVehicleSounds::Unk0x004fd0c0()
{
    if (m_active && m_heard && !m_muted && !m_quiet && m_hasSiren) {
        m_siren.Unk0x004ff340();
    }
}

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

struct CUnkNumberRow {
    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            int* items = (int*) operator new(capacity * sizeof(int));
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    int* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkLimitedSound {
    int m_sound; // 0x00
    float m_limit; // 0x04
};

// The sounds that are playing.
struct CUnkPlayingRow : CUnkNumberRow {
    bool Has(const int& p_sound) const
    {
        for (int i = 0; i < m_count; i++) {
            if (m_items[i] == p_sound) {
                return true;
            }
        }
        return false;
    }
};

// The sounds that stop above a speed.
struct CUnkLimitedRow {
    void Remove(int p_index, int p_count)
    {
        if (p_count) {
            CUnkLimitedSound** to = m_items + p_index;
            CUnkLimitedSound** end = m_items + m_count;
            for (CUnkLimitedSound** from = m_items + p_index + p_count; from != end; from++) {
                *to = *from;
                to++;
            }
            for (CUnkLimitedSound** gone = m_items + m_count - p_count; gone != m_items + m_count; gone++) {
            }
            m_count -= p_count;
        }
    }

    CUnkLimitedSound** m_items;
    int m_count;
    int m_capacity;
};

class CUnkVehicleEngine {
public:
    void Unk0x004fe620(const float* p_speed);
    void Unk0x004fe710(bool p_on);
    void Unk0x004fe3a0(const float* p_speed);
    void Unk0x004fe170();
    void Unk0x004fe220();
    void Unk0x004fe2c0();
    void Unk0x004fe110();
    void SetSpeed(float p_speed) { m_speed = p_speed; }

    char m_unk0x00[0x14];
    int m_first;   // 0x14
    int* m_starts; // 0x18
    char m_unk0x1c[0x30 - 0x1c];
    unsigned int m_bankCount; // 0x30
    int m_startCount;         // 0x34
    bool m_on;                // 0x38
    char m_unk0x39[3];
    int m_bank; // 0x3c
    char m_unk0x40[0x48 - 0x40];
    float m_speed; // 0x48
    int m_unk0x4c;
    int m_kind;     // 0x50
    int m_lastKind; // 0x54
    char m_unk0x58[0x64 - 0x58];
    CUnkPlayingRow m_playing; // 0x64
    CUnkLimitedRow m_limited; // 0x70
};

// STUB: KNIGHTRIDER 0x004fe3a0
void CUnkVehicleEngine::Unk0x004fe3a0(const float* p_speed)
{
}

// FUNCTION: KNIGHTRIDER 0x004fe170
void CUnkVehicleEngine::Unk0x004fe170()
{
    for (int i = 0; i < m_limited.m_count;) {
        CUnkLimitedSound* limited = m_limited.m_items[i];
        if (m_speed >= limited->m_limit) {
            if (!m_playing.Has(limited->m_sound)) {
                Bank()->m_sounds[limited->m_sound]->Unk0x004d36b0();
            }
            delete limited;
            m_limited.Remove(i, 1);
        }
        else {
            i++;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004fe220
void CUnkVehicleEngine::Unk0x004fe220()
{
    m_lastKind = m_kind;
    m_playing.Add(m_first);
    Bank()->m_sounds[m_first]->Unk0x004d3680(1);
    m_kind = 0;
}

// FUNCTION: KNIGHTRIDER 0x004fe2c0
void CUnkVehicleEngine::Unk0x004fe2c0()
{
    m_lastKind = m_kind;
    if (m_bank >= 0 && static_cast<unsigned int>(m_bank) < m_bankCount) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(m_startCount); i++) {
            int sound = m_starts[i];
            m_playing.Add(sound);
            Bank()->m_sounds[sound]->Unk0x004d3680(1);
        }
        m_kind = 1;
    }
}

// FUNCTION: KNIGHTRIDER 0x004fe620
void CUnkVehicleEngine::Unk0x004fe620(const float* p_speed)
{
    if (m_on) {
        SetSpeed(*p_speed);
        switch (m_kind) {
        case 1:
            Unk0x004fe3a0(p_speed);
            break;
        }
        Unk0x004fe170();
    }
}

// FUNCTION: KNIGHTRIDER 0x004fe710
void CUnkVehicleEngine::Unk0x004fe710(bool p_on)
{
    if (m_on) {
        if (p_on) {
            switch (m_kind) {
            case 1:
                Unk0x004fe2c0();
                break;
            default:
                Unk0x004fe220();
                break;
            }
        }
        else {
            Unk0x004fe110();
        }
    }
}

class CUnkThrottle {
public:
    void Unk0x00502270(float p_value);
    void Unk0x005022a0(float p_change);
    bool Unk0x00501df0(char p_up);

    char m_unk0x00[8];
    float m_value; // 0x08
    float m_limit; // 0x0c
    char m_unk0x10[0x38 - 0x10];
    char m_up; // 0x38
};

class CUnkPropertySwapper {
public:
    void Unk0x00501d20(); // node_property_swap.cpp
};

// FUNCTION: KNIGHTRIDER 0x00501df0
bool CUnkThrottle::Unk0x00501df0(char p_up)
{
    if (m_up == p_up) {
        return false;
    }
    m_up = p_up;
    reinterpret_cast<CUnkPropertySwapper*>(this)->Unk0x00501d20();
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00502270
void CUnkThrottle::Unk0x00502270(float p_value)
{
    m_value = p_value;
    Unk0x00501df0(p_value > m_limit ? 1 : 0);
}

// FUNCTION: KNIGHTRIDER 0x005022a0
void CUnkThrottle::Unk0x005022a0(float p_change)
{
    float value = m_value + p_change;
    if (value < 0.0f) {
        value = 0.0f;
    }
    Unk0x00502270(value);
}

class CDaviMenuAnimationRef;
bool Unk0x005025c0(void* p_unk); // sibling_shapes.cpp

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp
};

int CompareText(const char* p_a, const char* p_b, int p_exact);

// FUNCTION: KNIGHTRIDER 0x005024b0
bool Unk0x005024b0(CUnk0x004820c0* p_left, CUnk0x004820c0* p_right)
{
    return CompareText(reinterpret_cast<const char*>(p_left->Unk0x004820c0()),
                       reinterpret_cast<const char*>(p_right->Unk0x004820c0()), 0)
               ? false
               : true;
}

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

// A node of the engine's tree, as far as the walk shows it.
class CUnkWalkedNode {
public:
    virtual void V00();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkWalkedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkWalkedNode* CastGroup(CUnkWalkedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

CDaviMenuAnimationRef** CopyPointers(CDaviMenuAnimationRef** p_first, CDaviMenuAnimationRef** p_last,
                                     CDaviMenuAnimationRef** p_to); // davi_menu_animation.cpp

// The row of nodes the four words start with.
struct CUnkNodeRow {
    void Add(CUnkWalkedNode* p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkWalkedNode** items = static_cast<CUnkWalkedNode**>(operator new(capacity * sizeof(CUnkWalkedNode*)));
            CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                         reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                         reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkWalkedNode*(p_item);
        m_count++;
    }

    CUnkWalkedNode** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkFourWords {
public:
    CUnkFourWords(int p_unk);
    void Unk0x00502600(int p_unk);

    int m_unk0x00[4];
};

// FUNCTION: KNIGHTRIDER 0x00502600
void CUnkFourWords::Unk0x00502600(int p_unk)
{
    CUnkWalkedNode* node = reinterpret_cast<CUnkWalkedNode*>(p_unk);
    if (Unk0x005025c0(node)) {
        reinterpret_cast<CUnkNodeRow*>(this)->Add(node);
    }
    for (unsigned int i = 0; i < node->m_count; i++) {
        CUnkWalkedNode* group = CastGroup(node->m_children[i]);
        if (group) {
            Unk0x00502600(reinterpret_cast<int>(group));
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x005025a0
CUnkFourWords::CUnkFourWords(int p_unk)
{
    m_unk0x00[0] = 0;
    m_unk0x00[1] = 0;
    m_unk0x00[2] = 0;
    m_unk0x00[3] = 0;
    Unk0x00502600(p_unk);
}

struct CUnkRevivalWords;

class CUnkRevived {
public:
    void Unk0x00501580(const CUnkRevivalWords& p_place); // object_revival.cpp
};

struct CUnkWaitingRow : public DaviArray<CUnkRevived*> {
    CUnkRevived*& Last() { return m_items[m_count - 1]; }
    void RemoveLast() { Remove(m_count - 1, 1); }
};

class CUnkMarkParent;

class CUnkKeyedStore {
public:
    void* Unk0x00500410(int p_key);
    void* Unk0x00500300(int p_key, int p_value);
    void Unk0x005003e0(int p_key, int p_value);

    char m_unk0x00[0x0c];
    int Number() const { return m_number; }

    int m_number; // 0x0c
    int m_gone;   // 0x10
    char m_unk0x14[0x3c - 0x14];
    CUnkMarkParent* m_parent;          // 0x3c
    void* m_source;                    // 0x40
    CUnkWaitingRow m_waiting; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x00500410
void* CUnkKeyedStore::Unk0x00500410(int p_key)
{
    if (m_waiting.Count() > 0) {
        CUnkRevived* revived = m_waiting.Last();
        m_waiting.RemoveLast();
        revived->Unk0x00501580(*reinterpret_cast<const CUnkRevivalWords*>(p_key));
        return revived;
    }
    return 0;
}

class CTriStrip;
CTriStrip* Unk0x005007e0(void* p_source); // strip_factory.cpp

class CUnkMarkNode;

class CUnkMarkParent {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Update(float p_time, bool p_children); // vtable+0x60
    virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Attach(CUnkMarkNode* p_child, bool p_first); // vtable+0x9c
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // effect_and_wheel_makers.cpp
};

struct CUnkMarkLevel {
    char m_unk0x00[0x0c];
    CUnkLevelObjects* m_objects; // 0x0c
};

// davi_game_object_skidmark.cpp has its constructor.
class CDaviGameObjectSkidMark {
public:
    CDaviGameObjectSkidMark(const DaviString& p_name, CTriStrip* p_strip, int p_place, CUnkKeyedStore* p_type);

    CUnkMarkNode* Node() const { return m_loaded ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_loaded;        // 0x94
    CUnkMarkNode* m_node; // 0x98
    char m_unk0x9c[0x110 - 0x9c];
};

#pragma auto_inline(off)
// Makes one more skid mark, as long as there are fewer than twenty.
// FUNCTION: KNIGHTRIDER 0x00500300
void* CUnkKeyedStore::Unk0x00500300(int p_key, int p_value)
{
    CDaviGameObjectSkidMark* mark = 0;
    if (m_number - m_gone < 20) {
        void* source = m_source;
        CTriStrip* strip = Unk0x005007e0(source);
        mark = new CDaviGameObjectSkidMark(DaviString::Format("Skid%d", Number()), strip, p_key, this);
        CUnkMarkParent* parent = m_parent;
        parent->Attach(mark->Node(), true);
        reinterpret_cast<CUnkSceneNodeTimer*>(parent)->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(parent)->Unk0x0056b5b0();
        parent->Update(-1.0f, true);
        reinterpret_cast<CUnkMarkLevel*>(p_value)->m_objects->Unk0x004b5560(mark);
    }
    return mark;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x005003e0
void CUnkKeyedStore::Unk0x005003e0(int p_key, int p_value)
{
    if (!Unk0x00500410(p_key)) {
        Unk0x00500300(p_key, p_value);
    }
}

struct CUnkSoundSpeed {
    char m_unk0x00[0x240];
    float m_speed; // 0x240
};

struct CUnkSoundOwner {
    char m_unk0x00[0x08];
    CUnkSoundSpeed* m_vehicle; // 0x08
};

class CUnkSpeedSound {
public:
    void Unk0x004fd010(bool& p_playing, const bool& p_wanted, int p_sound);

    CUnkSoundSpeed* Vehicle() const
    {
        CUnkSoundSpeed* vehicle = reinterpret_cast<CUnkSoundSpeed*>(m_owner);
        if (m_owner) {
            vehicle = m_owner->m_vehicle;
        }
        return vehicle;
    }

    char m_unk0x00[0x08];
    CUnkSoundOwner* m_owner; // 0x08
};

// The sound stops below a small speed and starts again when it is wanted.
// FUNCTION: KNIGHTRIDER 0x004fd010
void CUnkSpeedSound::Unk0x004fd010(bool& p_playing, const bool& p_wanted, int p_sound)
{
    if (static_cast<float>(fabs(Vehicle()->m_speed)) < 0.2f) {
        if (p_playing == true) {
            Bank()->m_sounds[p_sound]->Unk0x004d36b0();
            p_playing = false;
        }
    }
    else if (!p_playing && p_wanted == true) {
        Bank()->m_sounds[p_sound]->Unk0x004d3680(1);
        p_playing = true;
    }
}

class CUnkPairedSounds {
public:
    void Unk0x004ff4d0(bool p_on);

    char m_unk0x00[0x14];
    int m_first;  // 0x14
    int m_second; // 0x18
    bool m_playing; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004ff4d0
void CUnkPairedSounds::Unk0x004ff4d0(bool p_on)
{
    if (m_playing && !p_on) {
        Bank()->m_sounds[m_first]->Unk0x004d36b0();
        int second = m_second;
        Bank()->m_sounds[second]->Unk0x004d36b0();
    }
}

class CUnkSingleSound {
public:
    void Unk0x004c04f0(bool p_on);

    char m_unk0x00[0x08];
    bool m_playing; // 0x08
    char m_unk0x09[0x10 - 0x09];
    int m_sound; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004c04f0
void CUnkSingleSound::Unk0x004c04f0(bool p_on)
{
    if (p_on) {
        if (m_sound != -1) {
            Bank()->m_sounds[m_sound]->Unk0x004d3680(1);
            m_playing = true;
            return;
        }
    }
    else if (m_sound != -1) {
        Bank()->m_sounds[m_sound]->Unk0x004d36b0();
    }
    m_playing = false;
}
