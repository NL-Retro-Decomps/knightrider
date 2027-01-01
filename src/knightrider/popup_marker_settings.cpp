// What a marker reads from its settings: two ranges (LIKELY how near a vehicle has to come: only the names of the
// settings say so), another model and a sound. CGOPopUpMarker, CDaviGameState, CDaviIniFile, CDaviRC and
// CDaviSoundProperty are the game's names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS // the original calls it here

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

// GLOBAL: KNIGHTRIDER 0x00631e28
const char* g_unk0x00631e28 = "DetectionRange";

// GLOBAL: KNIGHTRIDER 0x00631e2c
const char* g_unk0x00631e2c = "PickUpRange";

// GLOBAL: KNIGHTRIDER 0x00631e30
const char* g_unk0x00631e30 = "ActiveChunkDistance";

// GLOBAL: KNIGHTRIDER 0x00631e34
const char* g_unk0x00631e34 = "HasAnimation";

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // small_calls.cpp: the sounds

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnkIniBools {
public:
    bool Unk0x004dbe50(const char* p_section, const char* p_key, bool p_value); // ini_file.cpp
};

class CUnk0x0043b300 {
public:
    void Unk0x0043b300(); // pointer_row_resets.cpp
};

class CUnkActivator {
public:
    void Unk0x00425510(CDaviIniFile* p_file); // activate_list.cpp
};

class CUnkHider {
public:
    void Unk0x00425180(int p_state); // small_states.cpp
};

struct CUnkPlace {
    void operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }

    float m_x;
    float m_y;
    float m_z;
};

// A place as the sound takes it: the second and the third axis change places.
struct CUnkSoundPlace {
    CUnkSoundPlace(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual void v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38(), v3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkKindObject* p_child, int p_unk); // vtable+0x9c

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
    char m_unk0x16[0x84 - 0x16];
    CUnkPlace m_place; // 0x84
    char m_unk0x90[0xe0 - 0x90];
    CUnk0x0043b300 m_unk0xe0; // 0xe0
};

struct CUnkMarkerNodeRef {
    CUnkKindObject* Get() const { return m_unk0x00 ? m_unk0x04 : 0; }

    bool m_unk0x00;
    CUnkKindObject* m_unk0x04; // 0x04
};

// A reader of scene files, of the engine (named_part_attaching.cpp).
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkKindObject** m_objects; // 0x54
    char m_unk0x58[0x98 - 0x58];
};

class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty(); // counted_deleting_destructors.cpp
    virtual void Read(CDaviIniFile* p_file); // vtable+0x04
    virtual void V08();
    virtual void SetPlace(const CUnkSoundPlace& p_place); // vtable+0x0c

    char m_unk0x08[0x14 - 0x08];
};

struct CUnkMarkerWorld {
    char m_unk0x00[0x28];
    float m_scale; // 0x28
};

struct CUnkMarkerLevel {
    char m_unk0x00[0x60];
    CUnkMarkerWorld* m_world; // 0x60
};

class CGOPopUpMarker {
public:
    bool Unk0x004251f0(CDaviIniFile* p_file, void* p_level, CUnk0x004844c0* p_application);

    char m_unk0x00[0x70];
    DaviString m_name; // 0x70
    char m_unk0x74[0x94 - 0x74];
    CUnkMarkerNodeRef m_node; // 0x94
    char m_unk0x9c[0xc8 - 0x9c];
    CDaviRCPtr<CDaviSoundProperty> m_sound; // 0xc8
    char m_unk0xcc[0xd0 - 0xcc];
    int m_chunks;      // 0xd0
    float m_detection; // 0xd4: squared after it is read
    float m_pickUp;    // 0xd8: squared after it is read
    char m_unk0xdc[0xe4 - 0xdc];
    bool m_animated; // 0xe4
};

// FUNCTION: KNIGHTRIDER 0x004251f0
bool CGOPopUpMarker::Unk0x004251f0(CDaviIniFile* p_file, void* p_level, CUnk0x004844c0* p_application)
{
    DaviString section(m_name);
    DaviString model;
    m_chunks = p_file->GetInt(section.Text(), g_unk0x00631e30, m_chunks);
    m_detection = p_file->GetFloat(section.Text(), g_unk0x00631e28, m_detection);
    m_pickUp = p_file->GetFloat(section.Text(), g_unk0x00631e2c, m_pickUp);
    m_animated = reinterpret_cast<CUnkIniBools*>(p_file)->Unk0x004dbe50(section.Text(), g_unk0x00631e34, m_animated);
    m_detection *= m_detection;
    m_pickUp *= m_pickUp;
    model = reinterpret_cast<CDaviSettingList*>(p_file)
                ->Unk0x004dc210(section.Text())
                ->Unk0x004dca10("ReplaceNif", "")
                ->Unk0x004dd850();
    if (model.Length() > 0) {
        CUnkStream stream;
        stream.Unk0x0059a450(p_application->Unk0x004844c0(model, "nif").Text());
        CDaviRCPtr<CUnkKindObject> node(stream.m_objects[0]);
        m_node.Get()->m_unk0xe0.Unk0x0043b300();
        m_node.Get()->Attach(node.Get(), 0);
    }
    if (reinterpret_cast<const bool*>(g_unk0x0065b5f4)[0x38] && p_file->FindSection("Sound")) {
        m_sound = new CDaviSoundProperty;
        m_sound->Read(p_file);
        CUnkPlace place = m_node.Get()->m_place;
        place *= g_unk0x0060e420 / static_cast<CUnkMarkerLevel*>(p_level)->m_world->m_scale;
        m_sound->SetPlace(CUnkSoundPlace(place.m_x, place.m_z, place.m_y));
    }
    m_node.Get()->m_flags |= 1;
    reinterpret_cast<CUnkActivator*>(this)->Unk0x00425510(p_file);
    reinterpret_cast<CUnkHider*>(this)->Unk0x00425180(0);
    return true;
}
