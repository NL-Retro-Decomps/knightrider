// The helicopter: its script, its sound and its place among what can be aimed at. CGOControllerChopper,
// CGOControllerChopperType, CAppMissionCompiler and CDaviGameObject are the game's names (from its RTTI); the other names are
// ours.
// This file has to be linked after davi_menu_animation.cpp and mission_compiler.cpp: the linker keeps the first constructor of
// CDaviRC (0x00422330) and the first deleting destructor of CArgument (0x00422340), and those made here differ.

// 0x00435ae0 calls 0x00401c40 (Release), 0x00401c20 (DeleteThis) and 0x00408b80 (the constructor of the base).
#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "mission_compiler.h"

extern const float g_unk0x0060e420; // 1.0f

// Found by trying, with AddNew below: with this depth the constructor of CDaviRC is a call for the candidate (0x00435d14) and
// in place for the argument of the script, as in the original.
#pragma inline_depth(3)

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

inline CUnkVector operator-(const CUnkVector& p_a, const CUnkVector& p_b)
{
    return CUnkVector(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

inline CUnkVector operator*(float p_scale, const CUnkVector& p_vector)
{
    return CUnkVector(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

inline CUnkVector operator/(const CUnkVector& p_vector, float p_by)
{
    return (g_unk0x0060e420 / p_by) * p_vector;
}

// What a script is called with: here a place. The others are in mission_compiler.cpp and static_pointers_552ea0.cpp.
namespace Daemon {
class CArgument : public CDaviRC {
public:
    CArgument(const CUnkVector& p_place) : m_unk0x08(5) { m_unk0x10 = new CUnkVector(p_place); }
    virtual ~CArgument(); // 0x00556730

    int m_unk0x08;         // 0x08: the kind
    DaviString m_unk0x0c;  // 0x0c
    CUnkVector* m_unk0x10; // 0x10
};
}

class CUnkScriptCompilerBox {
public:
    void Unk0x00556910(const Daemon::CArgument& p_argument); // mission_compiler.cpp: sets the value
};

// What the helicopter holds: as in played_back_vehicle_factory.cpp, but its end is a call here.
class CUnkScript : public CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_unk0x08;
    CUnkScriptCompilerBox m_location; // 0x0c
};

class CUnkChunkScripts {
public:
    CUnkScript* Unk0x005560b0(void* p_object, void* p_list, const DaviString& p_key); // played_back_vehicle_factory.cpp
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp

    // As in played_back_vehicle_factory.cpp.
    CDaviRC* Compiler()
    {
        if (!m_compiler.Get()) {
            m_compiler = reinterpret_cast<CDaviRC*>(new CAppMissionCompiler);
            bool messages = Unk0x00483ec0()
                                ->Unk0x004dc210("DaemonCompiler")
                                ->Unk0x004dca10("GenerateEventMessages", "0")
                                ->Unk0x004dd850()
                                .ToBool();
            if (messages) {
                reinterpret_cast<char*>(m_compiler.Get())[0x74] = 1;
            }
            else {
                reinterpret_cast<char*>(m_compiler.Get())[0x74] = 0;
            }
        }
        return m_compiler.Get();
    }

    char m_unk0x00[0x3b0];
    CDaviRCPtr<CDaviRC> m_compiler; // 0x3b0: a CAppMissionCompiler, held as what is counted
};

struct CUnkSoundHandle {
    CUnkSoundHandle() {}
    CUnkSoundHandle(const CUnkSoundHandle& p_other) : m_sound(p_other.m_sound) {}

    int m_sound;
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_value;
};

class CUnkFormSound {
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
    virtual void SetPlace(const CUnkVector& p_place); // vtable+0x30
    virtual void V34();
    virtual void V38();
    virtual void SetSpeed(const CUnkVector& p_speed); // vtable+0x3c

    void Unk0x004d3680(int p_unk); // leaf_methods_two.cpp: starts it
};

class CUnk0x004d2870 {
public:
    CUnkSoundHandle Unk0x004d2ba0(const DaviString& p_name, void* p_owner, int p_unk); // sound_settings.cpp

    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

static inline CUnkFormSound* Sound(int p_sound) { return g_unk0x0065b5f4->m_sounds[p_sound]; }

struct CUnkShownScale {
    char m_unk0x00[0x28];
    float m_unk0x28; // 0x28
};

class CDaviIniRawTextEntry;
class CFixedProperty;
struct IniUse;

template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const; // 0x004d9280, one copy for all of them
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940, one copy for many of them

    void* m_object;
};

class CGOControllerChopper;

// The candidate of target_collecting.cpp.
class CUnkTargetCandidate : public CDaviRC {
public:
    CUnkTargetCandidate(void* p_target, const DaviString& p_name) : m_target(p_target), m_name(p_name) {}
    virtual ~CUnkTargetCandidate();

    friend struct CUnkNewElement;

    void* m_target;    // 0x08
    DaviString m_name; // 0x0c
};

struct CUnkNewElement : public CDaviRCPtr<CFixedProperty> {
    CUnkNewElement(CUnkTargetCandidate* p_candidate)
    {
        m_object = p_candidate;
        if (p_candidate) {
            p_candidate->m_refs++;
        }
    }
};

// The sorted row of scene_colour_morpher.cpp, here with a name for a key.
class CUnkMorphedRow {
public:
    void InsertAt(int p_index, int p_count, const CUnkNewElement& p_item); // morphed_row_inserting.cpp
    int Add(const CUnkNewElement& p_item, const DaviString& p_key)
    {
        bool found;
        int index =
            reinterpret_cast<const DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString>*>(this)->Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        InsertAt(index, 1, p_item);
        return index;
    }

    int m_unk0x00[5];
    bool m_unique; // 0x14
};

struct CUnkTargetLevel {
    void AddCandidate(void* p_target, const DaviString& p_name)
    {
        AddNew(p_target, p_name);
    }
    void AddNew(void* p_target, const DaviString& p_name)
    {
        CUnkNewElement candidate(new CUnkTargetCandidate(p_target, p_name));
        m_candidates.Add(candidate, p_name);
    }

    char m_unk0x00[0x60];
    CUnkShownScale* m_scale; // 0x60
    char m_unk0x64[0xb4 - 0x64];
    CUnkMorphedRow m_candidates; // 0xb4
};

struct CUnkGoalTick {
    int m_unk0x00;
    float m_step; // 0x04
    int m_unk0x08;
    CUnkTargetLevel* m_level; // 0x0c
};

struct CUnkSceneNode {
    char m_unk0x00[0x84];
    CUnkVector m_place; // 0x84
};

// GLOBAL: KNIGHTRIDER 0x00635f78
// ??_R0?AVCGOControllerChopper@@@8

// 0xc4 bytes long, as in held_member_destructors.cpp.
class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    CUnkSceneNode* Node() const { return m_unk0x94 ? m_unk0x98 : 0; }

    char m_unk0x04[0x94 - 0x04];
    bool m_unk0x94;           // 0x94
    CUnkSceneNode* m_unk0x98; // 0x98
    char m_unk0x9c[0xa4 - 0x9c];
    bool m_unk0xa4; // 0xa4
    char m_unk0xa5[0xc4 - 0xa5];
};

class CGOController : public CDaviGameObject {
public:
    char m_unk0xc4[0xd0 - 0xc4];
};

class CGOControllerChopper : public CGOController {
public:
    void Unk0x00435e50(CUnkGoalTick* p_tick);

    int m_unk0xd0;                     // 0xd0: its sound
    CDaviRCPtr<CUnkScript> m_unk0xd4; // 0xd4
    CUnkVector m_unk0xd8;              // 0xd8: where the sound was
};

class CGOControllerChopperType {
public:
    void Unk0x00435ae0(CUnkTargetLevel* p_level, CUnk0x00483ec0* p_application, CDaviGameObject* p_object);
};

// Tells the script where the helicopter is, and moves its sound along. The second and third number of the place change places
// for the sound: LIKELY its world has the height second. While 0xa4 is set the sound is started and its speed stays zero.
// Does not match yet: where the sound is looked up (0x00435f41) eax and edx have changed places, and the sound itself is read
// one instruction later.
// FUNCTION: KNIGHTRIDER 0x00435e50
void CGOControllerChopper::Unk0x00435e50(CUnkGoalTick* p_tick)
{
    CUnkVector place = (g_unk0x0060e420 / p_tick->m_level->m_scale->m_unk0x28) * Node()->m_place;
    m_unk0xd4->m_location.Unk0x00556910(Daemon::CArgument(place));
    float height = place.m_y;
    place.m_y = place.m_z;
    place.m_z = height;
    CUnkVector speed(0.0f, 0.0f, 0.0f);
    CUnkFormSound* sound = Sound(m_unk0xd0);
    if (m_unk0xa4) {
        sound->Unk0x004d3680(1);
    }
    else {
        speed = (place - m_unk0xd8) / p_tick->m_step;
    }
    sound->SetPlace(place);
    sound->SetSpeed(speed);
    m_unk0xd8 = place;
}

// Gives a new helicopter its script, its sound and a place among the targets of the level.
// FUNCTION: KNIGHTRIDER 0x00435ae0
void CGOControllerChopperType::Unk0x00435ae0(
    CUnkTargetLevel* p_level, CUnk0x00483ec0* p_application, CDaviGameObject* p_object)
{
    CGOControllerChopper* chopper = dynamic_cast<CGOControllerChopper*>(p_object);
    {
        DaviString key("location");
        DaviString name("Chopper");
        chopper->m_unk0xd4 =
            reinterpret_cast<CUnkChunkScripts*>(p_application->Compiler())->Unk0x005560b0(chopper, &name, key);
    }
    CUnkVector place = chopper->Node()->m_place;
    chopper->m_unk0xd4->m_location.Unk0x00556910(Daemon::CArgument(place));
    {
        DaviString sound("Chopper");
        CUnk0x004d2870* sounds = g_unk0x0065b5f4;
        chopper->m_unk0xd0 = sounds->Unk0x004d2ba0(sound, CUnk0x004cbf90(0).m_value, 0).m_sound;
    }
    p_level->AddCandidate(chopper, "chopper");
}
