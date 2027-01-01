// Making a vehicle from its description and the files of its type. CDaviIniFakeFile and CVehicleBase are the game's names
// (from its RTTI), and so are the words of the settings; which others are, is in vehicle_making.h.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

class CDaviGameState;

// The linker folded the copy constructor with those of other pointers, and this is the name that it has here. It stands
// before vehicle_making.h because the compiler makes the general form as soon as a declaration there uses the pointer.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object; // 0x00
};

#include "vehicle_making.h"

class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // leaf_getters_100c.cpp
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

class CUnkObject0x00488e60;

class CUnkHolder0x0050ee10 {
public:
    CUnkObject0x00488e60* Unk0x0050ee10(); // lazy_holders.cpp
};

// The files of parts that are kept loaded.
class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
        CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk); // geometry_cache_parts.cpp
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

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp

struct CUnkTunedVehicle;
struct CUnkTunerContext;

class CUnkTuner {
public:
    void Unk0x0050f790(CUnkTunedVehicle* p_vehicle, CUnkTunerContext* p_context); // ini_file_openers.cpp
};

class CVehicleBase {
public:
    void Unk0x0050b240(int p_others, int p_extra); // vehicle_links_refill.cpp
};

static inline CDaviSettingCategory* Settings(IniSection* p_section)
{
    return reinterpret_cast<CDaviSettingCategory*>(p_section);
}

// As in cheap_traffic_vehicle_making.cpp.
static __forceinline DaviString NodeText(void* p_node)
{
    return Unk0x0048df10(p_node);
}

// Opens the files of the graphics and the sounds for the description, loads the node "Car_Humvee" (LIKELY the
// shape of the vehicle in the physics), puts it in its place, and has the type make the vehicle with it. The file of the
// graphics is optional: without it m_graphics stays 0. The file of the sounds is opened only when m_on is set (LIKELY: when
// the sounds are on). At the end the file with the settings is saved (0x004db300).
// Quirk of the original: the first name is made but not used.
// FUNCTION: KNIGHTRIDER 0x0050eed0
CVehicle* CVehicleType::Unk0x0050eed0(CCreateArgs* p_args, CUnkRaceContext* p_context)
{
    char physicsName[] = "physics";
    CDaviRCPtr<CUnkGraphicalNode> box;
    DaviString name = DaviString::Format("%s_%d", "Vehicle", m_unk0x0c);
    CDaviIniFileSystem* system = CDaviIniFileSystem::Default();
    DaviString settingsName = DaviString::Format("%s_%d.ini", p_args->m_name.Text(), p_args->m_number);
    CDaviIniFile* file = system->Open(p_context->Application()->Unk0x004844c0(settingsName, "vehicle"));
    // In a variable only for the match: with the call inside the next statement the code differs.
    IniSection* physics = file->FindSection(physicsName);
    DaviString physicsFile = Settings(physics)->Unk0x004dca10("physicsniffilename", "")->Unk0x004dd850();

    p_args->m_graphics = 0;
    {
        DaviString level = Unk0x0050ee70(p_args->m_level);
        DaviString graphicsFile;
        IniSection* graphics = file->FindSection(level.Text());
        if (graphics) {
            graphicsFile = Settings(graphics)->Unk0x004dca10("graphicsinifilename", "")->Unk0x004dd850();
            if (graphicsFile.Length() > 0) {
                DaviString path = p_context->Application()->Unk0x004844c0(graphicsFile, "vehicle");
                CDaviIniFile* opened = system->Open(path, false);
                if (opened) {
                    p_args->m_graphics = opened;
                }
            }
        }
    }
    if (g_unk0x0065b5f4->m_on) {
        DaviString soundsFile = reinterpret_cast<CDaviSettingList*>(file)
                                    ->Unk0x004dc210("audio")
                                    ->Unk0x004dca10("audibleinifilename", "VehicleSettings.ini")
                                    ->Unk0x004dd850();
        p_args->m_sounds = system->Open(p_context->Application()->Unk0x004844c0(soundsFile, "sound"));
    }

    DaviString physicsPath = p_context->Application()->Unk0x004844c0(physicsFile, "vehicle");
    CUnkLoadMode loading(3);
    reinterpret_cast<CUnkPartCache*>(reinterpret_cast<CUnkHolder0x0050ee10*>(this)->Unk0x0050ee10())
        ->Unk0x004892c0(physicsPath, CDaviRCPtr<NiNode>(0), "Car_Humvee", box, "", false);
    box->m_place = p_args->m_position;
    box->m_turn = p_args->m_turn;

    CDaviIniFakeFile settings(Unk0x0048dda0(box.Get()), NodeText(box.Get()));
    // The node, not a state of the game: see vehicle_making.h.
    CVehicle* vehicle =
        Unk0x0050f350(p_args, p_context, reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(box), &settings);
    reinterpret_cast<CUnkTuner*>(vehicle)->Unk0x0050f790(
        reinterpret_cast<CUnkTunedVehicle*>(p_args), reinterpret_cast<CUnkTunerContext*>(p_context));
    reinterpret_cast<CVehicleBase*>(vehicle)->Unk0x0050b240(1, 1);
    m_vehicles.Push(vehicle);
    static_cast<CDaviIniDiskFile*>(file)->Save();
    return vehicle;
}
