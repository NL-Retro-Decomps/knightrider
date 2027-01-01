// Makes a vehicle of the cheap traffic from its description and the settings of its model. CAICheapTrafficVehicle,
// CDaviIniFakeFile and CDaviGameState are the game's names (from its RTTI), and so are the words of the settings; the
// other names are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix33 {
    float m_values[9];
};

// The node of the box that stands for the vehicle.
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
    char m_unk0x08[0x2c - 0x08];
    CUnkMatrix33 m_turn; // 0x2c
    CUnkTriple3 m_place; // 0x50
};

// The counted pointer to it.
struct CUnkNodePointer {
    CUnkNodePointer() : m_object(0) {}
    ~CUnkNodePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CUnkGraphicalNode* operator->() const { return m_object; }
    CUnkGraphicalNode* Get() const { return m_object; }

    CUnkGraphicalNode* m_object; // 0x00
};

class CDaviRC;
class CUnkShared;

// What a vehicle is made from; the generator fills it in cheap_traffic_description.cpp.
struct CUnkTrafficDescription {
    DaviString m_name;              // 0x00
    DaviString m_model;             // 0x04
    CDaviRCPtr<CUnkShared> m_scene; // 0x08
    CUnkTriple3 m_place;            // 0x0c
    CUnkMatrix33 m_rotation;        // 0x18
    int m_level;                    // 0x3c: how much of the vehicle is drawn
    CDaviRCPtr<CDaviRC> m_unk0x40;
    CDaviIniFile* m_graphics;       // 0x44
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

class CUnkVehicleSet {
public:
    CUnk0x004844c0* Paths() const { return m_paths; }
    int Objects() const { return m_objects; }

    char m_unk0x00[0x08];
    CUnk0x004844c0* m_paths; // 0x08
    int m_objects;           // 0x0c
};

class CUnk0x00520050 {
public:
    DaviString Unk0x00520050(int p_level); // leaf_methods_choosing.cpp: "low", "medium" or "high"
};

class CUnkObject0x00488e60;

class CUnkHolder0x0051fa20 {
public:
    CUnkObject0x00488e60* Unk0x0051fa20(); // lazy_holders.cpp
};

// The files of parts that are kept loaded.
class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
                       CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk);
};

int Unk0x00432ac0(int p_unk); // leaf_methods_three.cpp
void Unk0x00432b80();         // leaf_getters_100d.cpp

// Set while the nodes of an object are loaded.
struct CUnkLoadMode {
    CUnkLoadMode(int p_mode) { Unk0x00432ac0(p_mode); }
    ~CUnkLoadMode() { Unk0x00432b80(); }
};

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text of the node's file

struct CUnkSoundHandle {
    int m_sound;

    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value);

    void* m_unk0x00;
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk);

    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

// The vehicle, as far as it is used here; cheap_traffic_vehicle.h has all of it.
class CAICheapTrafficVehicle {
public:
    void Unk0x00520910(const CUnkTrafficDescription* p_description, CUnkVehicleSet* p_set);

    CDaviGameState* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x000[0x94];
    bool m_hasNode;         // 0x94
    CDaviGameState* m_node; // 0x98
    char m_unk0x09c[0x2a4 - 0x9c];
    int m_sound; // 0x2a4
    int m_horn;  // 0x2a8
    char m_unk0x2ac[0x2e4 - 0x2ac];
    int m_horns; // 0x2e4
};

class CAICheapTrafficVehicleType {
public:
    CAICheapTrafficVehicle* Unk0x005200a0(
        CDaviRCPtr<CDaviGameState> p_state, int p_a, int p_b, int p_c, int p_d, int p_e); // cheap_traffic_factory.cpp
};

class CUnkHullPartRow {
public:
    int Unk0x0048f0b0(CDaviGameState* p_node);
};

class CUnkCarMaker {
public:
    void* Unk0x0051fb80(void* p_unk, void* p_object);

    char m_unk0x00[0x38];
    CUnkHullPartRow m_nodes; // 0x38
};

static inline CDaviSettingCategory* Settings(IniSection* p_section)
{
    return reinterpret_cast<CDaviSettingCategory*>(p_section);
}

// The steps in between are LIKELY: with them the compiler uses the registers and the stack as the original does.
static __forceinline DaviString NodeText(void* p_node)
{
    return Unk0x0048df10(p_node);
}

static __forceinline CUnk0x004d2870* Bank()
{
    return g_unk0x0065b5f4;
}

// FUNCTION: KNIGHTRIDER 0x0051fb80
void* CUnkCarMaker::Unk0x0051fb80(void* p_unk, void* p_object)
{
    CUnkTrafficDescription* description = static_cast<CUnkTrafficDescription*>(p_unk);
    CUnkVehicleSet* set = static_cast<CUnkVehicleSet*>(p_object);
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    DaviString name = DaviString::Format("%s_0.ini", description->m_name.Text());
    DaviString path = set->Paths()->Unk0x004844c0(name, "vehicle");
    CDaviIniFile* file = system->Open(path);
    DaviString level = reinterpret_cast<CUnk0x00520050*>(this)->Unk0x00520050(description->m_level);
    DaviString graphics = reinterpret_cast<CDaviSettingList*>(file)
                              ->Unk0x004dc210(level.Text())
                              ->Unk0x004dca10("graphicsinifilename", "")
                              ->Unk0x004dd850();
    graphics = set->Paths()->Unk0x004844c0(graphics, "vehicle");
    description->m_graphics = system->Open(graphics);

    // Without a section "Flash" the original passes these two on without a value.
    float minFlash;
    float maxFlash;
    IniSection* flash = file->FindSection("Flash");
    if (flash) {
        minFlash = Settings(flash)->Unk0x004dca10("MinFlashTime", "0.5")->Unk0x004dd850().ToFloat();
        maxFlash = Settings(flash)->Unk0x004dca10("MaxFlashTime", "1.0")->Unk0x004dd850().ToFloat();
    }
    IniSection* horns = file->FindSection("Horns");
    int hornCount = 2;
    if (horns) {
        hornCount = Settings(horns)->Unk0x004dca10("MaximumNumberOfHorns", "2")->Unk0x004dd850().ToInt();
    }

    char physicsName[] = "physics";
    IniSection* physics = file->FindSection(physicsName);
    CUnkNodePointer box;
    DaviString physicsFile = Settings(physics)->Unk0x004dca10("physicscheapfilename", "")->Unk0x004dd850();
    DaviString physicsPath = set->Paths()->Unk0x004844c0(physicsFile, "vehicle");
    CUnkLoadMode loading(3);
    reinterpret_cast<CUnkPartCache*>(reinterpret_cast<CUnkHolder0x0051fa20*>(this)->Unk0x0051fa20())
        ->Unk0x004892c0(physicsPath, CDaviRCPtr<NiNode>(0), "TrafficBox",
                         reinterpret_cast<CDaviRCPtr<CUnkGraphicalNode>&>(box), "", false);
    box->m_place = description->m_place;
    box->m_turn = description->m_rotation;

    CDaviIniFakeFile settings(Unk0x0048dda0(box.Get()), NodeText(box.Get()));
    CAICheapTrafficVehicle* vehicle = reinterpret_cast<CAICheapTrafficVehicleType*>(this)->Unk0x005200a0(
        reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(box), reinterpret_cast<int>(&settings), set->Objects(),
        reinterpret_cast<int>(set->Paths()), reinterpret_cast<int&>(minFlash), reinterpret_cast<int&>(maxFlash));
    vehicle->Unk0x00520910(description, set);
    vehicle->m_horns = hornCount;
    m_nodes.Unk0x0048f0b0(vehicle->Node());
    if (g_unk0x0065b5f4->m_on) {
        IniSection* sound = file->FindSection("Sound");
        if (sound) {
            DaviString soundName = Settings(sound)->Unk0x004dca10("SoundName", "")->Unk0x004dd850();
            if (soundName.Length()) {
                vehicle->m_sound = Bank()->Unk0x004d2ba0(soundName, CUnk0x004cbf90(0).m_unk0x00, 0).m_sound;
            }
        }
    }
    vehicle->m_horn = Bank()->Unk0x004d2ba0("Horn", CUnk0x004cbf90(0).m_unk0x00, 0).m_sound;
    static_cast<CDaviIniDiskFile*>(file)->Save();
    return vehicle;
}
