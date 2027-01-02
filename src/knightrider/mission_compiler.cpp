// The mission compiler's script commands. The class name is the game's (from its RTTI) and so are the
// names of the commands; the other names are ours.

#include "checked_list.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "mission_compiler.h"

#include <math.h>
#include <string.h>

// What a script question answers with.
namespace Daemon {
class CArgument : public CDaviRC {
public:
    CArgument(float p_value) : m_unk0x08(3) { m_unk0x10 = p_value; }
    CArgument(const DaviString& p_text) : m_unk0x08(4) { m_unk0x0c = p_text; }

    virtual ~CArgument();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    int m_unk0x08;        // 0x08: the kind
    DaviString m_unk0x0c; // 0x0c
    float m_unk0x10;      // 0x10

    static CDaviRCPtr<CArgument> s_unk0x0065c4a8; // false
    static CDaviRCPtr<CArgument> s_unk0x0065c4ac; // true
};
}

class CUnkScriptValue {
public:
    float Unk0x00556b80();
    const DaviString& Unk0x00556bf0();
    bool Unk0x00556ab0();
    const float* Unk0x00556d50();
    int Unk0x00556b20();
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CGOTogglePresence : public CDaviGameObject {
public:
    void Unk0x004363e0();
    void Unk0x00436400();
    void Unk0x00436420(int p_unk);
};

class CGOController : public CDaviGameObject {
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
    virtual void Unk0x3c(bool p_unk);

    void Unk0x0052df60(float p_time);

    char m_unk0x04[0xcc - 0x04];
    bool m_unk0xcc; // 0xcc
};

class CUnkScriptObjective {
public:
    char m_unk0x00[0x10];
    DaviString m_unk0x10; // 0x10
};

class CUnkScriptObjectives {
public:
    char m_unk0x00[0x8];
    CUnkScriptObjective** m_unk0x08; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    int m_unk0x18; // 0x18: the one at work, or below zero
};

class CUnkScriptClock {
public:
    char m_unk0x00[0x3c];
    float m_unk0x3c; // 0x3c
};

class CVehicle {
public:
    virtual ~CVehicle();
};

class CUnkScriptSpm {
public:
    char m_unk0x00[0x24];
    void* m_unk0x24; // 0x24
    char m_unk0x28[0x90 - 0x28];
    int m_unk0x90; // 0x90: the difficulty
    char m_unk0x94[0xa0 - 0x94];
    int m_unk0xa0;  // 0xa0
    bool m_unk0xa4; // 0xa4
    char m_unk0xa5;
    bool m_unk0xa6; // 0xa6
    char m_unk0xa7[0x208 - 0xa7];
    bool m_unk0x208; // 0x208
};

class CUnkScriptCar {
public:
    char m_unk0x00[0x3ac];
    CUnkScriptSpm* m_unk0x3ac; // 0x3ac
};

struct CUnkScriptContext {
    char m_unk0x00[0x8];
    CUnkScriptCar* m_unk0x08; // 0x08
};

class CUnk0x0050b9d0 {
public:
    void Unk0x0050b9d0(int p_unk);
};

class CUnk0x0050b950 {
public:
    void Unk0x0050b950(float p_brake);
};

class CUnk0x0050b930 {
public:
    void Unk0x0050b930(float p_gas);
};

class CUnk0x0050b9b0 {
public:
    void Unk0x0050b9b0(int p_unk);
};

class CUnk0x00435a60 {
public:
    void Unk0x00435a60(int p_unk);
};

class CUnk0x00435a40 {
public:
    void Unk0x00435a40(int p_unk1, int p_unk2);
};

class CUnk0x0050a740 {
public:
    void Unk0x0050a740(int p_unk);
};

class CUnkScriptDisplay {
public:
    void Unk0x00435a20(float p_first, float p_second, int p_third);
};

struct CUnkScriptVector {
    CUnkScriptVector() {}
    CUnkScriptVector(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

// Declared here as far as used; the functions are in the other files.
class CLeaf0x00436cf0 {
public:
    void Unk0x00436cf0();
};

class CLeaf0x00436d10 {
public:
    void Unk0x00436d10();
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk);

    char m_unk0x00[0x50];
    CUnkScriptVector m_position; // 0x50
};

struct CUnkScriptSceneObject {
    CUnkSceneNode* Node() const { return m_unk0x94 ? m_unk0x98 : 0; }

    char m_unk0x00[0x94];
    bool m_unk0x94;                 // 0x94
    CUnkSceneNode* m_unk0x98; // 0x98
};

struct CUnkScriptTarget {
    char m_unk0x00[0x08];
    CUnkScriptSceneObject* m_object; // 0x08
    void* m_marker;                  // 0x0c
    DaviString m_name;               // 0x10
    char m_unk0x14[0x20 - 0x14];
    float m_progress; // 0x20
    char m_unk0x24;
    bool m_active; // 0x25
    bool m_done;   // 0x26
};

struct CUnkScriptTargetRow {
    int Count() const { return m_count; }
    CUnkScriptTarget*& operator[](int p_index) { return m_items[p_index]; }

    CUnkScriptTarget** m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

class CUnkScriptTargets {
public:
    void Unk0x0041db20(const DaviString& p_name, CUnkScriptVector p_move);
    void Unk0x0041dbd0(const DaviString& p_name, float p_progress);
    void Unk0x0041d8f0(const DaviString& p_name);
    void Unk0x0041d9b0(const DaviString& p_name);
    void Unk0x0041da80(const DaviString& p_name);
    void Unk0x0041dad0(const DaviString& p_name);

    // Goes on to the next active target, if there is one.
    void Advance()
    {
        if (m_targets.Count()) {
            if (m_current >= 0 && m_current < m_targets.Count() && m_targets[m_current]->m_marker) {
                reinterpret_cast<CLeaf0x00436d10*>(m_targets[m_current]->m_marker)->Unk0x00436d10();
            }
            for (unsigned int tried = 0; tried < (unsigned int) m_targets.Count(); tried++) {
                m_current++;
                if (m_current < 0 || m_current >= m_targets.Count()) {
                    m_current = 0;
                }
                if (m_targets[m_current]->m_active) {
                    if (m_targets[m_current]->m_marker) {
                        reinterpret_cast<CLeaf0x00436cf0*>(m_targets[m_current]->m_marker)->Unk0x00436cf0();
                    }
                    return;
                }
            }
            m_current = -1;
        }
    }

    char m_unk0x00[0x08];
    CUnkScriptTargetRow m_targets; // 0x08
    int m_current; // 0x14
};

struct CUnkScriptBody {
    char m_unk0x00[0xdc];
    void* m_unk0xdc; // 0xdc
    char m_unk0xe0[0x198 - 0xe0];
    bool m_unk0x198; // 0x198
    bool m_unk0x199; // 0x199
};

class CKittVehicle : public CVehicle {
public:
    char m_unk0x04[0x3a4 - 0x04];
    void Unk0x00430710(int p_unk);
    void Unk0x00430740(int p_unk);
    void Unk0x00430790(const DaviString& p_name);
    CUnk0x00435a60* Display() const { return reinterpret_cast<CUnk0x00435a60*>(m_unk0x494); }

    int m_unk0x3a4; // 0x3a4
    char m_unk0x3a8[0x400 - 0x3a8];
    int m_unk0x400; // 0x400: how a target is searched
    char m_unk0x404[0x494 - 0x404];
    CUnkScriptClock* m_unk0x494;      // 0x494
    CUnkScriptObjectives* m_unk0x498; // 0x498

    CUnkScriptTargets* Targets() const { return reinterpret_cast<CUnkScriptTargets*>(m_unk0x498); }
};

struct CUnkScriptScale {
    char m_unk0x00[0x28];
    float m_unk0x28; // 0x28
};

class CUnkScriptPlayer {
public:
    CDaviGameObject* Unk0x004b56b0(const DaviString& p_name);

    char m_unk0x00[0x60];
    CUnkScriptScale* m_unk0x60; // 0x60
    char m_unk0x64[0xcc - 0x64];
    CVehicle* m_unk0xcc; // 0xcc
};

// A counted pointer to an object of the scene.
struct CUnkScriptProxy {
    char m_unk0x00[0x8];
    void* m_object; // 0x08
};

template <class T>
class CUnkScriptPtr {
public:
    T* Object() const { return static_cast<T*>(m_proxy->m_object); }
    T* Get() const { return !m_proxy ? 0 : Object(); }
    T* operator->() const { return static_cast<T*>(m_proxy->m_object); }

    CUnkScriptProxy* m_proxy;
};

class CUnkScriptTalker {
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
    virtual void Unk0x38(int p_unk, const DaviString& p_text);

    int Unk0x004b7e80();

    char m_unk0x04[0xdc - 0x04];
    DaviString m_unk0xdc; // 0xdc: the name
};

struct CUnkScriptActor {
    char m_unk0x00[0x8];
    CUnkScriptBody* m_unk0x08; // 0x08
};

struct CUnkScriptSwitch {
    char m_unk0x00[0x120];
    DaviString m_unk0x120; // 0x120: the name
    bool m_unk0x124;       // 0x124
};

class CUnk0x00508cd0 {
public:
    void Unk0x00508cd0(); // mission_state_steps.cpp
};

class CUnkScriptCompilerBox {
public:
    void Unk0x00556910(const Daemon::CArgument& p_argument);
};

struct CUnkScriptZones {
    char m_unk0x00[0x554];
    char* m_unk0x554; // 0x554
};

struct CUnkScriptTalkers {
    char m_unk0x00[0x8];
    CUnkScriptPtr<CUnkScriptTalker>* m_unk0x08; // 0x08
    int m_unk0x0c;                              // 0x0c
};

struct CUnkScriptTrack {
    void Unk0x0052d750();

    char m_unk0x00[0xec];
    int m_unk0xec; // 0xec
};

struct CUnkScriptAnimation {
    char m_unk0x00[0x70];
    DaviString m_unk0x70; // 0x70: the name
    char m_unk0x74[0x100 - 0x74];
    CUnkScriptPtr<CUnkScriptTrack> m_unk0x100; // 0x100
};

struct CUnkScriptSoundTrigger {
    char m_unk0x00[0x128];
    bool m_unk0x128;       // 0x128
    DaviString m_unk0x12c; // 0x12c: the name
};

class CUnkScriptWorld {
public:
    char m_unk0x00[0x78];
    CUnkScriptPlayer* m_unk0x78;              // 0x78
    CUnkScriptPtr<CUnkScriptTalker>* m_unk0x7c; // 0x7c
    unsigned int m_unk0x80;                   // 0x80
    int m_unk0x84;
    CUnkScriptActor* m_unk0x88; // 0x88
    int m_unk0x8c;
    CUnkScriptPtr<CKittVehicle> m_unk0x90; // 0x90
    CUnkScriptPtr<CUnkScriptSwitch>* m_unk0x94; // 0x94
    unsigned int m_unk0x98;                     // 0x98
    int m_unk0x9c;
    CUnkScriptPtr<CUnkScriptAnimation>* m_unk0xa0; // 0xa0
    int m_unk0xa4;                                 // 0xa4
    int m_unk0xa8;
    CUnkScriptPtr<CUnkScriptSoundTrigger>* m_unk0xac; // 0xac
    int m_unk0xb0;                                    // 0xb0
    int m_unk0xb4;
    int m_unk0xb8; // 0xb8: the mission
    float m_unk0xbc; // 0xbc
};

static inline CUnkScriptWorld* World()
{
    return reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464);
}

float Unk0x004cbad0(float p_value, float p_low, float p_high);

struct CUnkScriptSound {
    CUnkScriptSound() {}
    CUnkScriptSound(const CUnkScriptSound& p_other) : m_sound(p_other.m_sound) {}

    int m_sound;
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(int p_id) : m_sound(reinterpret_cast<void*>(p_id)) {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    void* m_sound;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2b60(const DaviString& p_name, int p_unk1, int p_unk2);
};

class CUnkFormSound {
public:
    void Unk0x004d3680(bool p_unk);
};

struct CUnkScriptSoundBank {
    char m_unk0x00[0x1c];
    CheckedList<CUnkFormSound*> m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkSoundRecord {
    int m_unk0x00;
    int m_index; // 0x04
};

class CUnk0x004e8470 {
public:
    void* Unk0x004e8470(const DaviString& p_name); // name_lookups.cpp
};

struct CUnkTextRecord;

struct CUnkSourceHandle {
    CUnkSourceHandle() {}
    CUnkSourceHandle(const CUnkSourceHandle& p_other) : m_id(p_other.m_id) {}

    int m_id;
};

class CUnkSources {
public:
    CUnkSourceHandle Unk0x004d2c10(const CUnkTextRecord& p_record, bool p_first,
                                   bool p_second); // table_counts_and_sources.cpp

    char m_unk0x00[0x1c];
    char** m_records; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnkPathed;
int Unk0x004e8390(const DaviString& p_first, const DaviString& p_second); // forwards_by_member.cpp
int Unk0x004e83b0(CUnkPathed* p_path, const DaviString& p_name);             // menu_sound_settings.cpp

// A table the speaker searches with a comparison of its own.
template <class F>
struct CUnkSpeakerTable {
    CUnkSpeakerTable(F p_compare, bool p_flag)
        : m_items(0), m_count(0), m_capacity(0), m_unk0x0c(0), m_compare(p_compare), m_flag(p_flag)
    {
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
    int m_unk0x0c;
    F m_compare; // 0x10
    bool m_flag; // 0x14
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();
    CUnkSoundHandle Unk0x004e8550(const DaviString& p_name);

    static CUnkScriptSpeaker* Get();

    virtual ~CUnkScriptSpeaker();

    CUnkSpeakerTable<int (*)(const DaviString&, const DaviString&)> m_sounds; // 0x04
    CUnkSpeakerTable<int (*)(CUnkPathed*, const DaviString&)> m_paths;          // 0x1c
    int m_unk0x34;
    float m_unk0x38;
    float m_unk0x3c;
    bool m_unk0x40;
    bool m_unk0x41;
    float m_unk0x44;
    float m_unk0x48;
    DaviString m_unk0x4c; // 0x4c
};

// GLOBAL: KNIGHTRIDER 0x0065bbf0
CUnkScriptSpeaker* g_unk0x0065bbf0;

inline CUnkScriptSpeaker* CUnkScriptSpeaker::Get()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

static inline CVehicle* ScriptVehicle()
{
    return reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78->m_unk0xcc;
}

static inline float Distance(const float* p_from, const float* p_to)
{
    return static_cast<float>(sqrt((p_to[0] - p_from[0]) * (p_to[0] - p_from[0]) +
        (p_to[1] - p_from[1]) * (p_to[1] - p_from[1]) + (p_to[2] - p_from[2]) * (p_to[2] - p_from[2])));
}

static inline CKittVehicle* ScriptKitt()
{
    return dynamic_cast<CKittVehicle*>(ScriptVehicle());
}

// the stubs below must stay calls
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00556b80
float CUnkScriptValue::Unk0x00556b80()
{
    return 0.0f;
}

// STUB: KNIGHTRIDER 0x00556bf0
const DaviString& CUnkScriptValue::Unk0x00556bf0()
{
    return *reinterpret_cast<const DaviString*>(this);
}

// STUB: KNIGHTRIDER 0x00556ab0
bool CUnkScriptValue::Unk0x00556ab0()
{
    return false;
}

// STUB: KNIGHTRIDER 0x00556b20
int CUnkScriptValue::Unk0x00556b20()
{
    return 0;
}

// Matched in tiny_calls.cpp.
class CUnkHolderUser {
public:
    void Unk0x00436420(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x004363e0
void CGOTogglePresence::Unk0x004363e0()
{
    if (!*(char*)((char*)this + 0x138)) {
        *(char*)((char*)this + 0x138) = 1;
        reinterpret_cast<CUnkHolderUser*>(this)->Unk0x00436420(1);
    }
}

// FUNCTION: KNIGHTRIDER 0x00436400
void CGOTogglePresence::Unk0x00436400()
{
    if (*(char*)((char*)this + 0x138)) {
        *(char*)((char*)this + 0x138) = 0;
        reinterpret_cast<CUnkHolderUser*>(this)->Unk0x00436420(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x00430710
void CKittVehicle::Unk0x00430710(int p_unk)
{
    switch (p_unk) {
    case 2:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4f8) = true;
        break;
    case 1:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4f0) = true;
        break;
    case 0:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4e8) = true;
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x00430740
void CKittVehicle::Unk0x00430740(int p_unk)
{
    switch (p_unk) {
    case 2:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4f8) = false;
        break;
    case 1:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4f0) = false;
        break;
    case 0:
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4e8) = false;
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x0041d8f0
void CUnkScriptTargets::Unk0x0041d8f0(const DaviString& p_name)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            m_targets[i]->m_active = true;
            if (m_current < 0) {
                Advance();
            }
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0041d9b0
void CUnkScriptTargets::Unk0x0041d9b0(const DaviString& p_name)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            m_targets[i]->m_active = false;
            Advance();
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0041da80
void CUnkScriptTargets::Unk0x0041da80(const DaviString& p_name)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            m_targets[i]->m_done = true;
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0041dad0
void CUnkScriptTargets::Unk0x0041dad0(const DaviString& p_name)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            m_targets[i]->m_done = false;
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00435a20
void CUnkScriptDisplay::Unk0x00435a20(float p_first, float p_second, int p_third)
{
    *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x3c) = p_second;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x38) = 0;
    *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x40) = p_first;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x58) = p_third;
}

// FUNCTION: KNIGHTRIDER 0x004cbad0
float Unk0x004cbad0(float p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        return p_low;
    }
    if (p_value > p_high) {
        return p_high;
    }
    return p_value;
}

// FUNCTION: KNIGHTRIDER 0x0041db20
void CUnkScriptTargets::Unk0x0041db20(const DaviString& p_name, CUnkScriptVector p_move)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            CUnkScriptTarget* target = m_targets[i];
            target->m_object->Node()->m_position = p_move;
            target->m_object->Node()->Unk0x0056af70(0.0f, true);
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x0041dbd0
void CUnkScriptTargets::Unk0x0041dbd0(const DaviString& p_name, float p_progress)
{
    for (unsigned int i = 0; i < (unsigned int) m_targets.Count(); i++) {
        CUnkScriptTarget* target = m_targets[i];
        const char* name = p_name.Text();
        if (!_strcmpi(target->m_name.Text(), name)) {
            m_targets[i]->m_progress = p_progress;
            return;
        }
    }
}

// STUB: KNIGHTRIDER 0x00556d50
const float* CUnkScriptValue::Unk0x00556d50()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00556910
void CUnkScriptCompilerBox::Unk0x00556910(const Daemon::CArgument& p_argument)
{
}

// STUB: KNIGHTRIDER 0x00556730
Daemon::CArgument::~CArgument()
{
}

// FUNCTION: KNIGHTRIDER 0x004e7ef0
CUnkScriptSpeaker::CUnkScriptSpeaker()
    : m_sounds(Unk0x004e8390, true), m_paths(Unk0x004e83b0, false), m_unk0x34(0), m_unk0x38(1.0f), m_unk0x3c(1.0f),
      m_unk0x40(true), m_unk0x41(true)
{
    m_unk0x48 = m_unk0x3c;
    m_unk0x44 = m_unk0x38;
}

class CUnkVolumes {
public:
    void Unk0x004e87d0(float p_volume); // menu_sound_settings.cpp
    void Unk0x004e8820(float p_volume); // menu_sound_settings.cpp
};

// The other handlers of the slider are in window_button_handlers.cpp. These two stand here, with the speaker's
// accessor put in place.
class CUnkFormSlider {
public:
    void Unk0x0053baa0(float p_value);
    void Unk0x0053baf0(float p_value);
};

// FUNCTION: KNIGHTRIDER 0x0053baa0
void CUnkFormSlider::Unk0x0053baa0(float p_value)
{
    reinterpret_cast<CUnkVolumes*>(CUnkScriptSpeaker::Get())->Unk0x004e8820(p_value);
}

// FUNCTION: KNIGHTRIDER 0x0053baf0
void CUnkFormSlider::Unk0x0053baf0(float p_value)
{
    reinterpret_cast<CUnkVolumes*>(CUnkScriptSpeaker::Get())->Unk0x004e87d0(p_value);
}

// FUNCTION: KNIGHTRIDER 0x004e8550
CUnkSoundHandle CUnkScriptSpeaker::Unk0x004e8550(const DaviString& p_name)
{
    CUnkSoundHandle none(-1);
    CUnkSoundRecord* record =
        static_cast<CUnkSoundRecord*>(reinterpret_cast<CUnk0x004e8470*>(this)->Unk0x004e8470(p_name));
    if (record) {
        CUnkSources* sources = reinterpret_cast<CUnkSources*>(g_unk0x0065b5f4);
        CUnkSourceHandle source =
            sources->Unk0x004d2c10(*reinterpret_cast<CUnkTextRecord*>(sources->m_records[record->m_index] + 4), false,
                                   false);
        return *reinterpret_cast<CUnkSoundHandle*>(&source);
    }
    return none;
}

// FUNCTION: KNIGHTRIDER 0x00430790
void CKittVehicle::Unk0x00430790(const DaviString& p_name)
{
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x40c) = true;
    int sound = reinterpret_cast<int>(g_unk0x0065b5f4->Unk0x004d2b60(p_name, 0, 0).m_sound);
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x3ec) = sound;
    reinterpret_cast<CUnkScriptSoundBank*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x004d3680(0);
}

// FUNCTION: KNIGHTRIDER 0x004b7e80
int CUnkScriptTalker::Unk0x004b7e80()
{
    void* p_object = *(void**)((char*)this + 0x90);
    if (!p_object) {
        return 0;
    }
    return *(int*)((char*)p_object + 8);
}

extern const float g_unk0x00613b5c;

inline void SetUnkTrackKey(void* p_track, float p_first)
{
    char* track = reinterpret_cast<char*>(p_track);
    *reinterpret_cast<float*>(track + 0xd4) = p_first;
    *reinterpret_cast<float*>(track + 0xd8) = g_unk0x00613b5c;
    *reinterpret_cast<float*>(track + 0xdc) = 1.0f;
}

// FUNCTION: KNIGHTRIDER 0x0052d750
void CUnkScriptTrack::Unk0x0052d750()
{
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0xd1) = true;
    SetUnkTrackKey(this, *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0xe4));
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0xe0) = true;
}

// Matched in time_controller.cpp.
class TimeController {
public:
    void SetAll(float p_value);
};

struct CUnkTimeControllerLink {
    char m_unk0x00[8];
    TimeController* m_target; // 0x08
};

struct CUnkTimeControllerRef {
    TimeController* Get() const { return !m_link ? 0 : m_link->m_target; }

    CUnkTimeControllerLink* m_link;
};

class CAppGameObjectDedicated : public CDaviGameObject {
public:
    char m_unk0x04[0x100 - 0x04];
    CUnkTimeControllerRef m_timeController; // 0x100
};

struct CUnkGameObjectLink {
    char m_unk0x00[8];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkGameObjectRef {
    CDaviGameObject* Get() const
    {
        CDaviGameObject* object = reinterpret_cast<CDaviGameObject*>(m_link);
        if (object) {
            object = m_link->m_object;
        }
        return object;
    }

    CUnkGameObjectLink* m_link;
};

// FUNCTION: KNIGHTRIDER 0x0052df60
void CGOController::Unk0x0052df60(float p_time)
{
    CUnkGameObjectRef& ref = *reinterpret_cast<CUnkGameObjectRef*>(reinterpret_cast<char*>(this) + 0xc8);
    CAppGameObjectDedicated& object = dynamic_cast<CAppGameObjectDedicated&>(*ref.Get());
    if (object.m_timeController.Get()) {
        object.m_timeController.Get()->SetAll(p_time);
    }
}

// FUNCTION: KNIGHTRIDER 0x00437ac0
Daemon::CArgument* MissionCommand0x00437ac0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    p_context->m_unk0x08->m_unk0x3ac->m_unk0xa4 = true;
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437ae0
Daemon::CArgument* MissionCommand0x00437ae0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptSpm* spm = p_context->m_unk0x08->m_unk0x3ac;
    if (!spm->m_unk0x208) {
        spm->m_unk0xa6 = true;
        spm->m_unk0xa0 = 1;
        int sound = reinterpret_cast<int>(g_unk0x0065b5f4->Unk0x004d2b60("MISSION_FAILED", 0, 0).m_sound);
        reinterpret_cast<CUnkScriptSoundBank*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x004d3680(0);
    }
    return 0;
}

// GLOBAL: KNIGHTRIDER 0x00635fa0
// ??_R0?AVCGOController@@@8

// FUNCTION: KNIGHTRIDER 0x00437b60
Daemon::CArgument* MissionCommand0x00437b60(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptPlayer* player = reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78;
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    int time = p_arguments.m_items[1]->Unk0x00556b20();
    CGOController* controller = dynamic_cast<CGOController*>(player->Unk0x004b56b0(name));
    if (controller) {
        controller->Unk0x0052df60(time * 0.01f);
        controller->m_unk0xcc = true;
        controller->Unk0x3c(true);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437bf0
Daemon::CArgument* MissionCommand0x00437bf0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    World()->m_unk0x88->m_unk0x08->m_unk0x198 = false;
    World()->m_unk0x88->m_unk0x08->m_unk0x199 = false;
    static_cast<CUnk0x0050b9d0*>(World()->m_unk0x88->m_unk0x08->m_unk0xdc)->Unk0x0050b9d0(1);
    static_cast<CUnk0x0050b950*>(World()->m_unk0x88->m_unk0x08->m_unk0xdc)->Unk0x0050b950(1.0f);
    static_cast<CUnk0x0050b930*>(World()->m_unk0x88->m_unk0x08->m_unk0xdc)->Unk0x0050b930(0.0f);
    static_cast<CUnk0x0050b9b0*>(World()->m_unk0x88->m_unk0x08->m_unk0xdc)->Unk0x0050b9b0(1);
    return 0;
}

// GLOBAL: KNIGHTRIDER 0x00636030
// ??_R0?AVCGOTogglePresence@@@8

// FUNCTION: KNIGHTRIDER 0x00437c90
Daemon::CArgument* MissionCommand0x00437c90(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptPlayer* player = reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464)->m_unk0x78;
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    bool on = p_arguments.m_items[1]->Unk0x00556ab0();
    CGOTogglePresence* toggle = dynamic_cast<CGOTogglePresence*>(player->Unk0x004b56b0(name));
    if (toggle) {
        if (on) {
            toggle->Unk0x004363e0();
        }
        else {
            toggle->Unk0x00436400();
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437d20
Daemon::CArgument* MissionCommand0x00437d20(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    float time = p_arguments.m_items[0]->Unk0x00556b80();
    World()->m_unk0xbc = time;
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437d40
Daemon::CArgument* MissionCommand0x00437d40(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (unsigned int i = 0; i < World()->m_unk0x80; i++) {
        CUnkScriptTalker* talker = World()->m_unk0x7c[i].Get();
        if (!_strcmpi(talker->m_unk0xdc.Text(), name.Text())) {
            talker->Unk0x38(0, "");
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437de0
Daemon::CArgument* MissionCommand0x00437de0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430710(0);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437e10
Daemon::CArgument* MissionCommand0x00437e10(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430740(0);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437e40
Daemon::CArgument* MissionCommand0x00437e40(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430710(1);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437e70
Daemon::CArgument* MissionCommand0x00437e70(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430740(1);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437ea0
Daemon::CArgument* MissionCommand0x00437ea0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041d8f0(value->Unk0x00556bf0());
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437ef0
Daemon::CArgument* MissionCommand0x00437ef0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041d9b0(value->Unk0x00556bf0());
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437f40
Daemon::CArgument* MissionCommand0x00437f40(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041da80(value->Unk0x00556bf0());
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437f90
Daemon::CArgument* MissionCommand0x00437f90(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041dad0(value->Unk0x00556bf0());
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00437fe0
Daemon::CArgument* MissionCommand0x00437fe0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        int laps = p_arguments.m_items[0]->Unk0x00556b20();
        int done = World()->m_unk0x90->m_unk0x3a4;
        World()->m_unk0x90->Display()->Unk0x00435a60(1);
        reinterpret_cast<CUnk0x00435a40*>(World()->m_unk0x90->m_unk0x494)->Unk0x00435a40(done + 1, laps);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438050
Daemon::CArgument* MissionCommand0x00438050(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        float side = 0.0f;
        if (!_strcmpi(p_arguments.m_items[0]->Unk0x00556bf0().Text(), "forward")) {
            side = 1.0f;
        }
        else if (!_strcmpi(p_arguments.m_items[0]->Unk0x00556bf0().Text(), "backward")) {
            side = -1.0f;
        }
        else if (!_strcmpi(p_arguments.m_items[0]->Unk0x00556bf0().Text(), "none")) {
            side = 0.0f;
        }
        float time = p_arguments.m_items[1]->Unk0x00556b80();
        int count = p_arguments.m_count > 2 ? p_arguments.m_items[2]->Unk0x00556b20() : 20;
        if (side == 0.0f) {
            World()->m_unk0x90->Display()->Unk0x00435a60(0);
        }
        else {
            World()->m_unk0x90->Display()->Unk0x00435a60(2);
            reinterpret_cast<CUnkScriptDisplay*>(World()->m_unk0x90->m_unk0x494)->Unk0x00435a20(side, time, count);
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004381a0
Daemon::CArgument* MissionCommand0x004381a0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        float damage = Unk0x004cbad0(p_arguments.m_items[0]->Unk0x00556b80(), 0.0f, 1.0f);
        reinterpret_cast<CUnk0x0050a740*>(World()->m_unk0x90.operator->())->Unk0x0050a740(*reinterpret_cast<int*>(&damage));
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438200
Daemon::CArgument* MissionCommand0x00438200(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    float value = p_arguments.m_items[0]->Unk0x00556b80();
    float low = p_arguments.m_items[1]->Unk0x00556b80();
    float high = p_arguments.m_items[2]->Unk0x00556b80();
    float part = Unk0x004cbad0((value - low) / (high - low), 0.0f, 1.0f);
    return new Daemon::CArgument(part);
}

// FUNCTION: KNIGHTRIDER 0x004382b0
Daemon::CArgument* MissionCommand0x004382b0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    float progress = Unk0x004cbad0(p_arguments.m_items[1]->Unk0x00556b80(), 0.0f, 1.0f);
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041dbd0(value->Unk0x00556bf0(), progress);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438320
Daemon::CArgument* MissionCommand0x00438320(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        reinterpret_cast<CUnk0x00508cd0*>(reinterpret_cast<char*>(World()->m_unk0x90.operator->()) + 0x324)
            ->Unk0x00508cd0();
    }
    return 0;
}

// Does not match yet: the vector is built through other registers and places on the stack.
// FUNCTION: KNIGHTRIDER 0x00438350
Daemon::CArgument* MissionCommand0x00438350(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        float scale = World()->m_unk0x78->m_unk0x60->m_unk0x28;
        const float* offset = p_arguments.m_items[1]->Unk0x00556d50();
        CUnkScriptVector move(scale * offset[0], scale * offset[1], scale * offset[2]);
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Targets()->Unk0x0041db20(value->Unk0x00556bf0(), move);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004383f0
Daemon::CArgument* MissionCommand0x004383f0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptZones* zones = reinterpret_cast<CUnkScriptZones*>(World()->m_unk0x90.operator->());
        reinterpret_cast<CUnkScriptCompilerBox*>(zones->m_unk0x554 + 0xc)
            ->Unk0x00556910(Daemon::CArgument(DaviString("")));
    }
    return 0;
}


// FUNCTION: KNIGHTRIDER 0x004385b0
Daemon::CArgument* MissionCommand0x004385b0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        CUnkScriptValue* value = p_arguments.m_items[0];
        World()->m_unk0x90->Unk0x00430790(value->Unk0x00556bf0());
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004385f0
Daemon::CArgument* MissionCommand0x004385f0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (unsigned int i = 0; i < World()->m_unk0x98; i++) {
        CUnkScriptSwitch* item = World()->m_unk0x94[i].Get();
        if (item && !_strcmpi(item->m_unk0x120.Text(), name.Text())) {
            item->m_unk0x124 = true;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438680
Daemon::CArgument* MissionCommand0x00438680(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (unsigned int i = 0; i < World()->m_unk0x98; i++) {
        CUnkScriptSwitch* item = World()->m_unk0x94[i].Get();
        if (item && !_strcmpi(item->m_unk0x120.Text(), name.Text())) {
            item->m_unk0x124 = false;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438710
Daemon::CArgument* MissionCommand0x00438710(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    int sound = reinterpret_cast<int>(CUnkScriptSpeaker::Get()->Unk0x004e8550(name).m_sound);
    reinterpret_cast<CUnkScriptSoundBank*>(g_unk0x0065b5f4)->m_sounds[sound]->Unk0x004d3680(0);
    return 0;
}

// Does not match yet: two registers are swapped.
// FUNCTION: KNIGHTRIDER 0x00438790
Daemon::CArgument* MissionCommand0x00438790(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    CUnkScriptTalkers* talkers = reinterpret_cast<CUnkScriptTalkers*>(World()->m_unk0x78);
    if (talkers) {
        for (int i = 0; i < talkers->m_unk0x0c; i++) {
            CUnkScriptTalker* talker = talkers->m_unk0x08[i].Get();
            if (talker && !talker->Unk0x004b7e80()) {
                talker->Unk0x38(0, name);
            }
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438810
Daemon::CArgument* MissionCommand0x00438810(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString method = p_arguments.m_items[0]->Unk0x00556bf0();
    if (World()->m_unk0x90.Get()) {
        if (!_strcmpi(method.Text(), "closest")) {
            World()->m_unk0x90->m_unk0x400 = 0;
        }
        else if (!_strcmpi(method.Text(), "prefer forward")) {
            World()->m_unk0x90->m_unk0x400 = 1;
        }
        else if (!_strcmpi(method.Text(), "prefer backward")) {
            World()->m_unk0x90->m_unk0x400 = 2;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438900
Daemon::CArgument* MissionCommand0x00438900(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (int i = 0; i < World()->m_unk0xa4; i++) {
        CUnkScriptAnimation* animation = World()->m_unk0xa0[i].Get();
        if (animation && animation->m_unk0x70.FindNoCase(name, 0) >= 0 && animation->m_unk0x100.Get()) {
            animation->m_unk0x100.Get()->Unk0x0052d750();
            break;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004389b0
Daemon::CArgument* MissionCommand0x004389b0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430710(2);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004389e0
Daemon::CArgument* MissionCommand0x004389e0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    if (World()->m_unk0x90.Get()) {
        World()->m_unk0x90->Unk0x00430740(2);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00438a10
Daemon::CArgument* MissionCommand0x00438a10(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (int i = 0; i < World()->m_unk0xb0; i++) {
        CUnkScriptSoundTrigger* trigger = World()->m_unk0xac[i].Get();
        if (trigger && !trigger->m_unk0x12c.FindNoCase(name, 0)) {
            trigger->m_unk0x128 = true;
            break;
        }
    }
    return 0;
}

// Does not match yet: the differences of the coordinates are loaded in another order.
// FUNCTION: KNIGHTRIDER 0x00438aa0
Daemon::CArgument* MissionCommand0x00438aa0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptValue* from = p_arguments.m_items[0];
    CUnkScriptValue* to = p_arguments.m_items[1];
    const float* first = from->Unk0x00556d50();
    float distance = Distance(first, to->Unk0x00556d50());
    return p_arguments.m_items[2]->Unk0x00556b80() < distance ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                                             : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// Does not match yet: the differences of the coordinates are loaded in another order.
// FUNCTION: KNIGHTRIDER 0x00438b10
Daemon::CArgument* MissionCommand0x00438b10(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptValue* from = p_arguments.m_items[0];
    CUnkScriptValue* to = p_arguments.m_items[1];
    const float* first = from->Unk0x00556d50();
    float distance = Distance(first, to->Unk0x00556d50());
    return p_arguments.m_items[2]->Unk0x00556b80() >= distance ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                                             : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// FUNCTION: KNIGHTRIDER 0x00438b80
Daemon::CArgument* MissionCommand0x00438b80(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    float time = ScriptKitt()->m_unk0x494->m_unk0x3c;
    return p_arguments.m_items[0]->Unk0x00556b80() <= time ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                                   : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// Does not match yet: a few registers differ.
// FUNCTION: KNIGHTRIDER 0x00438be0
Daemon::CArgument* MissionCommand0x00438be0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptObjectives* objectives = ScriptKitt()->m_unk0x498;
    if (objectives->m_unk0x18 >= 0) {
        CUnkScriptObjective* objective = objectives->m_unk0x08[objectives->m_unk0x18];
        if (!_strcmpi(objective->m_unk0x10.Text(), p_arguments.m_items[0]->Unk0x00556bf0().Text())) {
            return Daemon::CArgument::s_unk0x0065c4ac.Get();
        }
    }
    return Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// FUNCTION: KNIGHTRIDER 0x00438c50
Daemon::CArgument* MissionCommand0x00438c50(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    return World()->m_unk0xbc <= 0.0f ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                      : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// FUNCTION: KNIGHTRIDER 0x00438c80
Daemon::CArgument* MissionCommand0x00438c80(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    int laps = -1;
    if (World()->m_unk0x90.Get()) {
        laps = World()->m_unk0x90->m_unk0x3a4;
    }
    return laps >= p_arguments.m_items[0]->Unk0x00556b20() ? Daemon::CArgument::s_unk0x0065c4ac.Get()
                                                          : Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// FUNCTION: KNIGHTRIDER 0x00438cd0
Daemon::CArgument* MissionCommand0x00438cd0(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    bool finished = true;
    DaviString name = p_arguments.m_items[0]->Unk0x00556bf0();
    for (int i = 0; i < World()->m_unk0xa4; i++) {
        CUnkScriptAnimation* animation = World()->m_unk0xa0[i].Get();
        if (animation && animation->m_unk0x70.FindNoCase(name, 0) >= 0 && animation->m_unk0x100.Get()) {
            finished = animation->m_unk0x100.Get()->m_unk0xec == 3;
        }
    }
    if (finished) {
        return Daemon::CArgument::s_unk0x0065c4ac.Get();
    }
    return Daemon::CArgument::s_unk0x0065c4a8.Get();
}

// STUB: KNIGHTRIDER 0x005563b0
void CUnkScriptCompiler::Unk0x005563b0(const DaviString& p_name, MissionCommand p_command)
{
}

// GLOBAL: KNIGHTRIDER 0x00659464
CAppMissionCompiler* g_unk0x00659464;

// FUNCTION: KNIGHTRIDER 0x00436d90
CAppMissionCompiler::CAppMissionCompiler()
{
    g_unk0x00659464 = this;
    Unk0x005563b0("submission_success", MissionCommand0x00437ac0);
    Unk0x005563b0("submission_fail", MissionCommand0x00437ae0);
    Unk0x005563b0("start_go_controller", MissionCommand0x00437b60);
    Unk0x005563b0("disable_kitt", MissionCommand0x00437bf0);
    Unk0x005563b0("toggle_presence", MissionCommand0x00437c90);
    Unk0x005563b0("set_timer", MissionCommand0x00437d20);
    Unk0x005563b0("start_physics_sim", MissionCommand0x00437d40);
    Unk0x005563b0("enable_spm", MissionCommand0x00437de0);
    Unk0x005563b0("disable_spm", MissionCommand0x00437e10);
    Unk0x005563b0("enable_turbo_boost", MissionCommand0x00437e40);
    Unk0x005563b0("disable_turbo_boost", MissionCommand0x00437e70);
    Unk0x005563b0("enable_target", MissionCommand0x00437ea0);
    Unk0x005563b0("disable_target", MissionCommand0x00437ef0);
    Unk0x005563b0("display_laps", MissionCommand0x00437fe0);
    Unk0x005563b0("display_time", MissionCommand0x00438050);
    Unk0x005563b0("set_damage_kitt", MissionCommand0x004381a0);
    Unk0x005563b0("interpolate", MissionCommand0x00438200);
    Unk0x005563b0("set_scan_progress", MissionCommand0x004382b0);
    Unk0x005563b0("reset_kitt_race", MissionCommand0x00438320);
    Unk0x005563b0("move_target_to", MissionCommand0x00438350);
    Unk0x005563b0("reset_last_zone", MissionCommand0x004383f0);
    Unk0x005563b0("get_difficulty_value", MissionCommand0x00438490);
    Unk0x005563b0("kitt_say", MissionCommand0x004385b0);
    Unk0x005563b0("enable_mct", MissionCommand0x004385f0);
    Unk0x005563b0("disable_mct", MissionCommand0x00438680);
    Unk0x005563b0("play_sound", MissionCommand0x00438710);
    Unk0x005563b0("send_trigger_event", MissionCommand0x00438790);
    Unk0x005563b0("show_target", MissionCommand0x00437f40);
    Unk0x005563b0("hide_target", MissionCommand0x00437f90);
    Unk0x005563b0("set_target_search_method", MissionCommand0x00438810);
    Unk0x005563b0("stop_animation", MissionCommand0x00438900);
    Unk0x005563b0("enable_ski_mode", MissionCommand0x004389b0);
    Unk0x005563b0("disable_ski_mode", MissionCommand0x004389e0);
    Unk0x005563b0("enable_sound_trigger", MissionCommand0x00438a10);
    Unk0x005563b0("distance_exceeds", MissionCommand0x00438aa0);
    Unk0x005563b0("distance_within", MissionCommand0x00438b10);
    Unk0x005563b0("time_elapsed", MissionCommand0x00438b80);
    Unk0x005563b0("target_scanned", MissionCommand0x00438be0);
    Unk0x005563b0("timer_reached_zero", MissionCommand0x00438c50);
    Unk0x005563b0("finished_n_laps", MissionCommand0x00438c80);
    Unk0x005563b0("animation_is_finished", MissionCommand0x00438cd0);
}
