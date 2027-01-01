// Making a mine from its settings. CONFIRMED: 0x00423490 is slot 0 of the vtable of CGOMineType (0x0060f15c), and it
// makes an object of 0x134 bytes with the constructor of CGOMine. CGOMineType, CGOMine, CDaviGameObject and
// CDaviSoundProperty are the game's names (from its RTTI), the others are ours. CDaviGameState is the game's too, but
// LIKELY of another class than the node that has it here: custom_traffic_making.cpp says why.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

// The section of a mine and the names of its settings, as they are in the file.
// GLOBAL: KNIGHTRIDER 0x00631df8
const char* g_mineSection = "Mine";

// GLOBAL: KNIGHTRIDER 0x00631dfc
const char* g_vehicleDamageKey = "VehicleDamage";

// GLOBAL: KNIGHTRIDER 0x00631e00
const char* g_stateKey = "State";

// GLOBAL: KNIGHTRIDER 0x00631e04
const char* g_powerKey = "Power";

// GLOBAL: KNIGHTRIDER 0x00631e08
const char* g_rangeKey = "Range";

// GLOBAL: KNIGHTRIDER 0x00631e0c
const char* g_durationKey = "Duration";

// GLOBAL: KNIGHTRIDER 0x00631e10
const char* g_chunkDistActivateKey = "ChunkDistActivate";

// GLOBAL: KNIGHTRIDER 0x00631e14
const char* g_chunkDistExplodeKey = "ChunkDistExplode";

// GLOBAL: KNIGHTRIDER 0x00631e18
const char* g_explodeRangeKey = "ExplodeRange";

// GLOBAL: KNIGHTRIDER 0x00631e1c
const char* g_defaultState = "Inactive";

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

// One part of a hull, and the pointer to it, as in target_settings.cpp.
class CUnkHullPart;

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_object(0) {}
    void operator=(const CUnkHullPartPtr& p_other); // 0x0043ba90
    ~CUnkHullPartPtr();                             // 0x00490a00

    CUnkHullPart* m_object; // 0x00
};

// The parts of a node.
struct CUnkHullParts {
    void Clear()
    {
        for (unsigned int i = 0; i < m_count; i++) {
            m_items[i] = CUnkHullPartPtr();
        }
        m_count = 0;
        m_capacity = 0;
    }

    void* m_unk0x00;
    CUnkHullPartPtr* m_items; // 0x04
    int m_unk0x08;
    unsigned int m_count;    // 0x0c
    unsigned int m_capacity; // 0x10
};

// The node that the object is made for, see custom_traffic_making.cpp.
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
    char m_unk0x08[0xe0 - 0x08];
    CUnkHullParts m_parts; // 0xe0
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class NiNode;

// As in cheap_traffic_vehicle_making.cpp.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

class CUnkGraphicalNode {
public:
    virtual ~CUnkGraphicalNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The files of parts that are kept loaded.
class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
        CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk); // geometry_cache_parts.cpp

    char m_unk0x00[0x24];
};
typedef bool (CUnkPartCache::*CUnkPartGetter)(const DaviString& p_path, CDaviRCPtr<CDaviGameState> p_parent,
    const DaviString& p_name, CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk);

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

struct CUnkMineScale {
    char m_unk0x00[0x28];
    float m_unitsPerMeter; // 0x28
};

class CUnkLevelObjects {
public:
    char m_unk0x00[0x60];
    CUnkMineScale* m_scale; // 0x60
};

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

static inline void Swap(float& p_a, float& p_b)
{
    float a = p_a;
    p_a = p_b;
    p_b = a;
}

struct CUnkMinePoint {
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        // In steps, in the order of the original: it loads the scale first for these two. Found by trying.
        float y = p_scale;
        y *= m_y;
        m_y = y;
        float z = p_scale;
        z *= m_z;
        m_z = z;
    }

    float m_x;
    float m_y;
    float m_z;
};

class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty(); // counted_deleting_destructors.cpp
    virtual void Unk0x04(CDaviIniFile* p_file);
    virtual void Unk0x08();
    virtual void Unk0x0c(const CUnkMinePoint& p_place);

    char m_unk0x08[0x14 - 0x08];
};

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

struct CUnkMineNode {
    char m_unk0x00[0x84];
    CUnkMinePoint m_place; // 0x84
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();
    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp

    char m_unk0x04[0xc4 - 0x04];
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

// Members of CGOMine that other files have under these names.
class CUnk0x00423d70 {
public:
    void Unk0x00423d70(int p_unk);
};
class CUnk0x00423d80 {
public:
    void Unk0x00423d80(int p_unk);
};
class CUnk0x00423d90 {
public:
    void Unk0x00423d90(int p_unk);
};
class CUnk0x00423da0 {
public:
    void Unk0x00423da0(int p_unk);
};
class CUnk0x00423db0 {
public:
    void Unk0x00423db0(int p_unk);
};
class CUnkRange {
public:
    void Unk0x00423dc0(float p_range);
};
class CUnk0x00423df0 {
public:
    void Unk0x00423df0(int p_unk);
};
class CUnkNameLists {
public:
    void Unk0x00423f20(CDaviIniFile* p_file);
    void Unk0x004240d0(CDaviIniFile* p_file);
};

class CGOMine : public CDaviGameObject {
public:
    CGOMine(void* p_name, void* p_type); // game_object_constructors.cpp
    void Unk0x00423d30(int p_state);     // mine_states.cpp

    char m_unk0xc4[0xd4 - 0xc4];
    CDaviRCPtr<CDaviSoundProperty> m_sound; // 0xd4
    char m_unk0xd8[0xfc - 0xd8];
    float m_vehicleDamage; // 0xfc
    char m_unk0x100[0x134 - 0x100];
};

struct CUnkMineParts {
    CUnkMineNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x3c];
    int m_unk0x3c;
    char m_unk0x40[0x94 - 0x40];
    bool m_hasNode;       // 0x94
    CUnkMineNode* m_node; // 0x98
};

class CGOMineType {
public:
    CGOMine* Unk0x00423490(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkLevelObjects* p_level,
        CUnk0x004844c0* p_application);
    void Unk0x004231c0(CGOMine* p_mine, CDaviIniFile* p_file, CUnkLevelObjects* p_level, CUnk0x004844c0* p_application);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
    char m_unk0x10[0x34 - 0x10];
    CUnkPartCache m_cache; // 0x34
};

static inline CDaviSettingList* Settings(CDaviIniFile* p_file)
{
    return reinterpret_cast<CDaviSettingList*>(p_file);
}

// The answer of the first compare is not used: a mine without a file of its own goes on with the file "None".
// Range and ExplodeRange share a local: found by trying, it gives the temporaries their places on the stack.
// FUNCTION: KNIGHTRIDER 0x00423490
CGOMine* CGOMineType::Unk0x00423490(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkLevelObjects* p_level,
    CUnk0x004844c0* p_application)
{
    DaviString name;
    DaviString state;
    name = Settings(p_file)->Unk0x004dc210(g_mineSection)->Unk0x004dca10("IniFile", "None")->Unk0x004dd850();
    _strcmpi(name.Text(), "None");
    DaviString path = p_application->Unk0x004844c0(name, "Ini");
    CDaviIniFile* settings = CDaviIniFileSystem::Default()->Open(path);
    CGOMine* mine = new CGOMine(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(mine)->Unk0x004b7820(
        p_state.Get(), reinterpret_cast<CUnkMineParts*>(mine)->m_unk0x3c);
    // Two quirks of the original. The string itself goes to %s, without Text(), so that it gets the pointer to the data and
    // not to the text, which starts 6 bytes further. And this name is not used: the mine was made with that of IniFile.
    name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()), Number());
    int chunk = reinterpret_cast<IniSection*>(Settings(p_file)->Unk0x004dc210("Viz"))
                    ->GetString("ChunkNumber", "-1")
                    .ToInt();
    reinterpret_cast<CUnk0x00423df0*>(mine)->Unk0x00423df0(chunk);
    state = settings->ReadString(g_mineSection, g_stateKey, g_defaultState);
    if (_strcmpi(state.Text(), "Active") == 0) {
        mine->Unk0x00423d30(1);
    }
    else if (_strcmpi(state.Text(), "Inactive") == 0) {
        mine->Unk0x00423d30(0);
    }
    float power = settings->ReadString(g_mineSection, g_powerKey, "0.0").ToFloat();
    reinterpret_cast<CUnk0x00423d70*>(mine)->Unk0x00423d70(reinterpret_cast<int&>(power));
    float distance = settings->ReadString(g_mineSection, g_rangeKey, "0.0").ToFloat();
    reinterpret_cast<CUnk0x00423d80*>(mine)->Unk0x00423d80(reinterpret_cast<int&>(distance));
    distance = settings->ReadString(g_mineSection, g_explodeRangeKey, "-1").ToFloat();
    reinterpret_cast<CUnkRange*>(mine)->Unk0x00423dc0(distance);
    float duration = settings->ReadString(g_mineSection, g_durationKey, "0.0").ToFloat();
    reinterpret_cast<CUnk0x00423d90*>(mine)->Unk0x00423d90(reinterpret_cast<int&>(duration));
    int activate = settings->ReadString(g_mineSection, g_chunkDistActivateKey, "0").ToInt();
    reinterpret_cast<CUnk0x00423da0*>(mine)->Unk0x00423da0(activate);
    int explode = settings->ReadString(g_mineSection, g_chunkDistExplodeKey, "0").ToInt();
    reinterpret_cast<CUnk0x00423db0*>(mine)->Unk0x00423db0(explode);
    DaviString replacement = p_application->Unk0x004844c0(Settings(settings)
                                                              ->Unk0x004dc210(g_mineSection)
                                                              ->Unk0x004dca10("ReplaceNif", "ice mine a.nif")
                                                              ->Unk0x004dd850(),
        "nif");
    if (replacement.Length() > 0) {
        CDaviRCPtr<CUnkGraphicalNode> part;
        p_state->m_parts.Clear();
        (m_cache.*reinterpret_cast<CUnkPartGetter>(&CUnkPartCache::Unk0x004892c0))(
            replacement, p_state, "Scene Root", part, "", false);
    }
    Unk0x004231c0(mine, settings, p_level, p_application);
    if (g_unk0x0065b5f4->m_on && settings->FindSection("Sound")) {
        mine->m_sound = new CDaviSoundProperty;
        mine->m_sound->Unk0x04(settings);
        // Without a node this reads from address 0x84, as the original does.
        CUnkMinePoint place = reinterpret_cast<CUnkMineParts*>(mine)->Node()->m_place;
        place *= g_unk0x0060e420 / p_level->m_scale->m_unitsPerMeter;
        // The sounds have the second and the third axis the other way round.
        Swap(place.m_z, place.m_y);
        mine->m_sound->Unk0x0c(place);
    }
    reinterpret_cast<CUnkNameLists*>(mine)->Unk0x00423f20(settings);
    reinterpret_cast<CUnkNameLists*>(mine)->Unk0x004240d0(settings);
    mine->m_vehicleDamage = Settings(settings)
                                ->Unk0x004dc210(g_mineSection)
                                ->Unk0x004dca10(g_vehicleDamageKey, "0.1")
                                ->Unk0x004dd850()
                                .ToFloat();
    mine->Unk0x004b9740(p_state.Get(), true);
    return mine;
}
