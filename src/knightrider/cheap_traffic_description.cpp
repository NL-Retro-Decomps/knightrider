// The generator of cheap traffic describes a vehicle and has it made. CAICheapTrafficGenerator is the game's name
// (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix33 {
    float m_values[9];
};

extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

// A counted object that is deleted without the count being marked.
class CUnkShared {
public:
    virtual ~CUnkShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviIniFile;

// What a vehicle is made from.
struct CUnkTrafficDescription {
    DaviString m_name;              // 0x00
    DaviString m_model;             // 0x04
    CDaviRCPtr<CUnkShared> m_scene; // 0x08
    CUnkTriple3 m_place;            // 0x0c
    CUnkMatrix33 m_rotation;        // 0x18
    int m_level;                    // 0x3c: how much of the vehicle is drawn (0x0051fb80)
    CDaviRCPtr<CDaviRC> m_unk0x40;
    CDaviIniFile* m_graphics;       // 0x44: filled in by 0x0051fb80
};

struct CUnkTrafficNames {
    DaviString m_name;  // 0x00
    DaviString m_model; // 0x04
};

struct CUnkTrafficLevel {
    char m_unk0x00[0x08];
    CUnkShared* m_scene; // 0x08
};

struct CUnkTrafficTypes {
    char m_unk0x00[0x60];
    CUnkTrafficLevel* m_level; // 0x60
};

struct CUnkMakingWorld {
    char m_unk0x00[0x0c];
    CUnkTrafficTypes* m_types; // 0x0c
};

void Unk0x0051fa80(void* p_description, CUnkMakingWorld* p_world); // string_holders.cpp

// It gives the vehicle that its last call made, though string_holders.cpp has it without a result.
typedef void* (*CUnkMakeVehicle)(void* p_description, CUnkMakingWorld* p_world);

class CAICheapTrafficGenerator {
public:
    void* Unk0x0051f050(const CUnkTrafficNames* p_names, CUnkMakingWorld* p_world);

    char m_unk0x00[0x4c];
    CDaviRCPtr<CDaviRC> m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0051f050
void* CAICheapTrafficGenerator::Unk0x0051f050(const CUnkTrafficNames* p_names, CUnkMakingWorld* p_world)
{
    CUnkTrafficDescription description;
    description.m_name = p_names->m_name;
    description.m_model = p_names->m_model;
    description.m_scene = p_world->m_types->m_level->m_scene;
    description.m_place = CUnkTriple3(0.0f, 0.0f, 0.0f);
    description.m_rotation = g_unk0x0065cee0;
    description.m_level = 1;
    description.m_unk0x40 = m_unk0x4c;
    return reinterpret_cast<CUnkMakeVehicle>(Unk0x0051fa80)(&description, p_world);
}
