// Reading the sounds of an engine from the settings, from two kinds of file; which of the two is older is not known.
// CAudibleVehicleEngine, CGearAudio, CGearAudioSource and CDaviObjectWithRefProp are the game's names (from its RTTI), the
// others are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

struct IniEntry;

// Only declared, so that the growing stays a call. ini_file.h is not included because it has the bodies.
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00

    int Count() const { return m_count; }

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

// ini_file.h describes all of it.
struct IniSection {
    float GetFloatOrAdd(const char* p_key, float p_default);
    int GetIntOrAdd(const char* p_key, int p_default);

    DaviString m_name;              // 0x00
    DaviArray<IniEntry*> m_entries; // 0x04
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

class CDaviIniDiskFile {
public:
    bool Save(); // ini_file.h
};

struct CUnkEventId {
    int m_id;

    CUnkEventId() {}
    CUnkEventId(const CUnkEventId& p_other) : m_id(p_other.m_id) {}
};

class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker();                                                // mission_compiler.cpp
    CUnkEventId Unk0x004e8500(const DaviString& p_name, void* p_owner); // medium_passers.cpp

    char m_unk0x00[0x50];
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0; // mission_compiler.cpp

inline CUnkScriptSpeaker* ScriptSpeaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_unk0x00;
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers of a line
};

class CDaviGameState;

// As in ai_goal_cutting_off.cpp: the copy and the release of a counted pointer that are calls.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // game_state_tree.cpp
    ~CDaviRCPtr();                                         // 0x0043b940

    CDaviGameState* m_object;
};

class CDaviObjectRefProp;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr(); // 0x0043b680

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// 0x004da710 is declared with another return type in object_ref_prop.cpp. Here the result is released by 0x0043b680,
// the destructor of a CDaviObjectPtr, so the call goes through a pointer to a member with that return type.
typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A weak pointer to the vehicle: it holds what stands for the vehicle.
struct CUnkEngineVehicle {
    void Hold(CUnkMarked* p_value) { reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(p_value); }
    __forceinline void Set(CDaviObjectWithRefProp* p_vehicle)
    {
        if (!p_vehicle) {
            if (m_ref) {
                m_ref->Release();
            }
            m_ref = 0;
        }
        else {
            CDaviRCPtr<CDaviGameState> found(
                (p_vehicle->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            Hold(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    CDaviRC* m_ref; // 0x00
};

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp. The linker kept one copy of all
// functions with this code, and the casts below only serve to call that one.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

// A row of values of four bytes. The original has several copies of adding. The growing (0x0043bd00) and the new size
// (0x0052ef10) are those of rows of other types, as the linker kept one copy of each.
template <class T>
struct CUnkEngineRow {
    // With the new size worked out in place.
    __forceinline void Append(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    // With the whole growing in place.
    __forceinline void AddInPlace(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    // The same, with a call for the copying.
    __forceinline void AddWithCopy(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            CopyPointers(reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// How loud and how high a sample is at one number of revs. "Up" and "Down" are the words of the settings (0x004fda90).
// 0x004fe3a0 takes "Up" when the throttle of the vehicle (0xdc) is above zero, and also when it is not but the byte at 0xe8
// is set and the one at 0xe9 is not. Otherwise it takes "Down".
struct CUnkGearSample {
    // 0x00590110: stores the four. It lies among the functions of NetImmerse (data/knightrider.csv). LIKELY it is the
    // constructor of a class of that engine, and the linker kept one copy for both.
    CUnkGearSample(float p_volumeUp, float p_volumeDown, float p_pitchUp, float p_pitchDown);

    float m_volumeUp;   // 0x00
    float m_volumeDown; // 0x04
    float m_pitchUp;    // 0x08
    float m_pitchDown;  // 0x0c
};

class CAudibleVehicleEngine {
public:
    class CGearAudioSource {
    public:
        CGearAudioSource(); // deleting_destructors.cpp
        virtual ~CGearAudioSource();

        CUnkEngineRow<CUnkGearSample*> m_samples; // 0x04
    };

    class CGearAudio {
    public:
        CGearAudio(); // deleting_destructors.cpp
        virtual ~CGearAudio();

        CUnkEngineRow<CGearAudioSource*> m_sources; // 0x04
        CUnkEngineRow<float> m_revs;                // 0x10
    };

    virtual ~CAudibleVehicleEngine();

    void Unk0x004fd3b0(CDaviSettingList* p_file, CDaviObjectWithRefProp* p_vehicle, void** p_owner); // vtable+0x24
    void Unk0x004fda90(CDaviSettingList* p_file, CDaviObjectWithRefProp* p_vehicle, void** p_owner); // vtable+0x28

    char m_unk0x04[0x14 - 0x04];
    int m_idle;                          // 0x14
    CUnkEngineRow<int> m_samples;        // 0x18
    CUnkEngineRow<CGearAudio*> m_gears;  // 0x24
    unsigned int m_gearCount;            // 0x30
    unsigned int m_sourceCount;          // 0x34
    bool m_loaded;                       // 0x38
    char m_unk0x39[0x4c - 0x39];
    float m_stopDelay; // 0x4c
    char m_unk0x50[0x58 - 0x50];
    CUnkEngineRow<int> m_sounds; // 0x58
    char m_unk0x64[0x7c - 0x64];
    CUnkEngineVehicle m_vehicle; // 0x7c
};

inline IniSection* Section(CDaviSettingList* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(p_file->Unk0x004dc210(p_name));
}

// Reads the engine from a file with the sections "General", "DrivingSounds" (the names of the sounds), and for each gear
// one with its revs ("Gear1Keys") and one for each of its samples ("Gear1Source0"). A sample has four numbers for each of
// these revs.
// Quirks of the original: the sound for standing still gets no owner, where the others get that of p_owner; and a sample
// takes two from the number of its lines, so LIKELY its section has two lines that are not read here.
// FUNCTION: KNIGHTRIDER 0x004fd3b0
void CAudibleVehicleEngine::Unk0x004fd3b0(CDaviSettingList* p_file, CDaviObjectWithRefProp* p_vehicle, void** p_owner)
{
    m_vehicle.Set(p_vehicle);
    CDaviSettingCategory* general = p_file->Unk0x004dc210("General");
    m_stopDelay = reinterpret_cast<IniSection*>(general)->GetFloatOrAdd("StopDelay", 0.1f);
    m_gearCount = reinterpret_cast<IniSection*>(general)->GetIntOrAdd("NrOfGears", 0);
    m_sourceCount = reinterpret_cast<IniSection*>(general)->GetIntOrAdd("NrOfAudioSources", 0);
    m_idle = ScriptSpeaker()
                 ->Unk0x004e8500(general->Unk0x004dca10("SoundIdle", "")->Unk0x004dd850(), CUnk0x004cbf90(0).m_unk0x00)
                 .m_id;
    if (m_idle == -1) {
        return;
    }
    m_sounds.Append(m_idle);

    CDaviSettingCategory* driving = p_file->Unk0x004dc210("DrivingSounds");
    unsigned int soundCount = reinterpret_cast<IniSection*>(driving)->GetIntOrAdd(
        "COUNT", reinterpret_cast<IniSection*>(driving)->m_entries.Count());
    if (soundCount != m_sourceCount) {
        return;
    }
    for (unsigned int i = 0; i < m_sourceCount; i++) {
        int sound = ScriptSpeaker()
                        ->Unk0x004e8500(
                            driving->Unk0x004dca10(DaviString::Format("%d", i).Text(), "")->Unk0x004dd850(), *p_owner)
                        .m_id;
        if (sound == -1) {
            return;
        }
        m_sounds.Append(sound);
        m_samples.Append(sound);
    }

    for (unsigned int g = 0; g < m_gearCount; g++) {
        CGearAudio* gear = new CGearAudio;
        m_gears.Append(gear);
        DaviString name = DaviString::Format("Gear%d", g + 1);
        IniSection* keys = Section(p_file, (name + "Keys").Text());
        int keyCount = keys->GetIntOrAdd("COUNT", keys->m_entries.Count());
        for (int k = 0; k < keyCount; k++) {
            float key = keys->GetFloatOrAdd(DaviString::Format("key%d", k).Text(), 0.0f);
            gear->m_revs.Append(key);
        }
        for (unsigned int s = 0; s < m_sourceCount; s++) {
            CGearAudioSource* source = new CGearAudioSource;
            gear->m_sources.Append(source);
            DaviString section = name + DaviString::Format("Source%d", s);
            // Found by searching: with Section() here the registers differ.
            IniSection* values = reinterpret_cast<IniSection*>(p_file->Unk0x004dc210(section.Text()));
            int count = values->GetIntOrAdd("COUNT", values->m_entries.Count()) - 2;
            if (count != gear->m_revs.m_count) {
                return;
            }
            for (int v = 0; v < count; v++) {
                CDaviSettingInfo* info =
                    p_file->Unk0x004dc210(section.Text())->Unk0x004dca10(DaviString::Format("key%d", v).Text(), "");
                if (info->Unk0x004dd910() != 4) {
                    return;
                }
                CUnk0x004dd880* line = reinterpret_cast<CUnk0x004dd880*>(info);
                source->m_samples.AddInPlace(new CUnkGearSample(line->Unk0x004dd880(0), line->Unk0x004dd880(1),
                    line->Unk0x004dd880(2), line->Unk0x004dd880(3)));
            }
        }
    }
    m_loaded = true;
    reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
}

// Reads the engine from a file with all samples in the section "Engine Samples". Only the sounds of the first gear are
// read ("Gear1UpSample1" and so on), and the other gears play them too, with volumes and pitches of their own.
// All gears have the same highest revs, and only the first has other lowest revs; a sample has four numbers for each of
// the two.
// 0x004fbc30 calls this one.
// FUNCTION: KNIGHTRIDER 0x004fda90
void CAudibleVehicleEngine::Unk0x004fda90(CDaviSettingList* p_file, CDaviObjectWithRefProp* p_vehicle, void** p_owner)
{
    m_vehicle.Set(p_vehicle);
    IniSection* general = Section(p_file, "General");
    m_stopDelay = general->GetFloatOrAdd("StopDelay", 0.1f);
    m_gearCount = Section(p_file, "GearBox")->GetIntOrAdd("NrOfGears", 5);
    m_sourceCount = general->GetIntOrAdd("NrOfAudioSources", 2);
    float lowFirst = general->GetFloatOrAdd("RpmLowGear0", -450.0f);
    float low = general->GetFloatOrAdd("RpmLowGearN", 3500.0f);
    float high = general->GetFloatOrAdd("RpmHighGearN", 5500.0f);

    CDaviSettingCategory* samples = p_file->Unk0x004dc210("Engine Samples");
    m_idle = ScriptSpeaker()
                 ->Unk0x004e8500(samples->Unk0x004dca10("IdleSample", "")->Unk0x004dd850(), *p_owner)
                 .m_id;
    if (m_idle == -1) {
        return;
    }
    m_sounds.Append(m_idle);
    if (m_gearCount < 1) {
        return;
    }
    for (unsigned int i = 0; i < m_sourceCount; i++) {
        int sound = ScriptSpeaker()
                        ->Unk0x004e8500(
                            samples->Unk0x004dca10(DaviString::Format("Gear1UpSample%d", i + 1).Text(), "")
                                ->Unk0x004dd850(),
                            *p_owner)
                        .m_id;
        if (sound == -1) {
            return;
        }
        m_sounds.Append(sound);
        m_samples.Append(sound);
    }

    for (unsigned int g = 0; g < m_gearCount; g++) {
        CGearAudio* gear = new CGearAudio;
        m_gears.Append(gear);
        if (g == 0) {
            gear->m_revs.Add(lowFirst);
        }
        else {
            gear->m_revs.Add(low);
        }
        gear->m_revs.Add(high);
        for (unsigned int s = 0; s < m_sourceCount; s++) {
            CGearAudioSource* source = new CGearAudioSource;
            gear->m_sources.Add(source);
            for (int v = 0; v < 2; v++) {
                float volumeUp = reinterpret_cast<IniSection*>(samples)->GetFloatOrAdd(
                    DaviString::Format("Gear%dVolumeUpSample%dValue%d", g + 1, s + 1, v + 1).Text(), 0.0f);
                float volumeDown = reinterpret_cast<IniSection*>(samples)->GetFloatOrAdd(
                    DaviString::Format("Gear%dVolumeDownSample%dValue%d", g + 1, s + 1, v + 1).Text(), 0.0f);
                float pitchUp = reinterpret_cast<IniSection*>(samples)->GetFloatOrAdd(
                    DaviString::Format("Gear%dPitchUpSample%dValue%d", g + 1, s + 1, v + 1).Text(), 0.0f);
                float pitchDown = reinterpret_cast<IniSection*>(samples)->GetFloatOrAdd(
                    DaviString::Format("Gear%dPitchDownSample%dValue%d", g + 1, s + 1, v + 1).Text(), 0.0f);
                source->m_samples.AddWithCopy(new CUnkGearSample(volumeUp, volumeDown, pitchUp, pitchDown));
            }
        }
    }
    m_loaded = true;
    reinterpret_cast<CDaviIniDiskFile*>(p_file)->Save();
}
