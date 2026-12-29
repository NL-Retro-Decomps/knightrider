// The settings of the handbrake and of a target. CGOTargetType is the game's name; the other classes, the members
// and the functions have names of ours, the settings the game's.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x0060f610
extern const float g_unk0x0060f610;

// GLOBAL: KNIGHTRIDER 0x00631e50
const char* g_unk0x00631e50 = "Target1";

float Unk0x004cbad0(float p_value, float p_low, float p_high);

class CUnkHandbrake {
public:
    bool Unk0x00519b90(CDaviIniFile* p_file);

    bool m_unk0x00;  // 0x00: whether it is used
    float m_unk0x04; // 0x04: how many seconds it takes
    float m_unk0x08; // 0x08: the lowest speed, in metres a second
};

// Does not match yet: one move of the name stands in another place.
// FUNCTION: KNIGHTRIDER 0x00519b90
bool CUnkHandbrake::Unk0x00519b90(CDaviIniFile* p_file)
{
    char name[] = "Handbrake";
    bool created = false;
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingCategory*>(p_file->FindSection(name));
    if (!category) {
        category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(name);
        created = true;
    }
    m_unk0x00 = category->Unk0x004dca10("Use", "1")->Unk0x004dd850().ToBool();
    m_unk0x04 =
        Unk0x004cbad0(category->Unk0x004dca10("DurationSecs", "0.3")->Unk0x004dd850().ToFloat(), 0.0f, 1.0f);
    float speed =
        Unk0x004cbad0(category->Unk0x004dca10("MinSpeedKmph", "30.0")->Unk0x004dd850().ToFloat(), 50.0f, 300.0f);
    m_unk0x08 = speed * g_unk0x0060f610;
    return created;
}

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

// One part of a hull. It goes when the last pointer goes.
class CUnkHullPart {
public:
    virtual ~CUnkHullPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The pointer to a part: what CDaviRCPtr<T> is, written out because its two helpers are calls here.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    void operator=(const CUnkHullPartPtr& p_other);
    ~CUnkHullPartPtr();

    CUnkHullPart* m_object; // 0x00
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0043ba90
void CUnkHullPartPtr::operator=(const CUnkHullPartPtr& p_other)
{
    if (p_other.m_object) {
        p_other.m_object->AddRef();
    }
    if (m_object) {
        m_object->Release();
    }
    m_object = p_other.m_object;
}

// FUNCTION: KNIGHTRIDER 0x00490a00
CUnkHullPartPtr::~CUnkHullPartPtr()
{
    if (m_object) {
        m_object->Release();
    }
}
#pragma auto_inline(on)

class CUnkHull : public CDaviGameState {
public:
    void ClearParts()
    {
        for (unsigned int i = 0; i < m_count; i++) {
            m_parts[i] = CUnkHullPartPtr();
        }
        m_count = 0;
        m_capacity = 0;
    }

    char m_unk0x08[0xe4 - 0x08];
    CUnkHullPartPtr* m_parts;     // 0xe4
    int m_unk0xe8;                     // 0xe8
    unsigned int m_count;              // 0xec
    unsigned int m_capacity;           // 0xf0
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk);
};

class CUnkTarget {
public:
    char m_unk0x00[0xc4];
    DaviString m_unk0xc4; // 0xc4: its name
    DaviString m_unk0xc8; // 0xc8: the name of its hull
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk);
};

class CGOTargetType : public CUnk0x004bdeb0 {
public:
    CUnkTarget* Unk0x004333a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);
};

// FUNCTION: KNIGHTRIDER 0x004333a0
CUnkTarget* CGOTargetType::Unk0x004333a0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    CDaviSettingCategory* category = reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210("Target");
    DaviString name = category->Unk0x004dca10("Name", g_unk0x00631e50)->Unk0x004dd850();
    if (category->Unk0x004dca10("RemoveGraphics", "0")->Unk0x004dd850().ToBool()) {
        static_cast<CUnkHull*>(p_state.Get())->ClearParts();
    }
    DaviString hull = category->Unk0x004dca10("HullName", "")->Unk0x004dd850();
    CUnkTarget* target = static_cast<CUnkTarget*>(Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    target->m_unk0xc8 = hull;
    target->m_unk0xc4 = name;
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(target)->Unk0x004b7820(p_state.Get(), 3);
    return target;
}

class CUnk0x00517370 { // name guessed
public:
    ~CUnk0x00517370();

    CUnkHullPart* m_object; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x00517370
CUnk0x00517370::~CUnk0x00517370()
{
    if (m_object) {
        m_object->Release();
    }
}
