#ifndef VEHICLE_LIGHTING_H
#define VEHICLE_LIGHTING_H

// The lighting of a vehicle: one directional light that follows the colour of the ground below the vehicle.
// CVehicleLighting and CDaviGameLevelVizMgr are the game's names (from its RTTI), and CreateSun is too (a string at
// 0x00641fcc). NiDirectionalLight is the engine's. The other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

extern const float g_unk0x00613b5c; // -1.0

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    bool operator==(const CUnkTriple3& p_other) const
    {
        return m_x == p_other.m_x && m_y == p_other.m_y && m_z == p_other.m_z;
    }
    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }
    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
    CUnkTriple3 operator*(float p_factor) const
    {
        return CUnkTriple3(m_x * p_factor, m_y * p_factor, m_z * p_factor);
    }
    float Grey() const { return m_x * 0.299f + m_y * 0.587f + m_z * 0.114f; }
    float SquaredLength() const { return m_x * m_x + m_y * m_y + m_z * m_z; }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkColour4 {
    CUnkColour4() : m_r(0.0f), m_g(0.0f), m_b(0.0f), m_a(0.0f) {}

    float Sum() const { return m_r + m_g + m_b; }
    void operator*=(const float& p_by)
    {
        m_r *= p_by;
        m_g *= p_by;
        m_b *= p_by;
    }
    void operator/=(float p_by)
    {
        m_r /= p_by;
        m_g /= p_by;
        m_b /= p_by;
    }

    float m_r; // 0x00
    float m_g; // 0x04
    float m_b; // 0x08
    float m_a; // 0x0c
};

// Only the numbers of a turn. The one with the engine's functions is CUnkTurn in vehicle_morph_part.h.
struct CUnkTurnValues {
    float m_values[9]; // 0x00
};

// Counted by itself: its release does not mark the count.
class CUnkEngineNode {
public:
    virtual ~CUnkEngineNode();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Unk0x60(float p_time, bool p_all); // vtable+0x60
    virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Unk0x9c(CUnkEngineNode* p_child, bool p_first); // vtable+0x9c

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x2c - 0x08];
    CUnkTurnValues m_turn; // 0x2c
    CUnkTriple3 m_place; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkTurnValues m_worldTurn; // 0x60
    char m_unk0x84[0xe0 - 0x84];
};

// A light of the engine. Every change of it is counted. The name is CONFIRMED: the constructor stores the vtable
// 0x0061a1b8, whose second function gives the type at 0x0065cae0, and 0x00577aa0 gives that type this name.
class NiDirectionalLight : public CUnkEngineNode {
public:
    NiDirectionalLight(); // at 0x00577ac0

    void SetDimmer(float p_dimmer)
    {
        m_dimmer = p_dimmer;
        m_changes++;
    }
    void SetAmbient(const CUnkTriple3& p_colour)
    {
        m_ambient = p_colour;
        m_changes++;
    }
    void SetDiffuse(const CUnkTriple3& p_colour)
    {
        m_diffuse = p_colour;
        m_changes++;
    }
    void SetSpecular(const CUnkTriple3& p_colour)
    {
        m_specular = p_colour;
        m_changes++;
    }

    bool m_on; // 0xe0
    char m_unk0xe1[0xec - 0xe1];
    int m_changes; // 0xec
    char m_unk0xf0[0xfc - 0xf0];
    float m_dimmer;         // 0xfc
    CUnkTriple3 m_ambient;  // 0x100
    CUnkTriple3 m_diffuse;  // 0x10c
    CUnkTriple3 m_specular; // 0x118
    char m_unk0x124[0x134 - 0x124];
};

// How far a change of colour is.
struct CUnkFadeTime {
    CUnkFadeTime(float p_length) { Start(p_length); }

    void Start(float p_length)
    {
        m_length = p_length;
        m_end = g_unk0x00613b5c;
        m_part = 1.0f;
        m_on = true;
    }
    // Whether the change goes on at this time.
    bool Step(float p_time)
    {
        bool on = true;
        if (m_length != g_unk0x00613b5c) {
            if (m_end == g_unk0x00613b5c) {
                m_end = p_time + m_length;
                m_part = 1.0f;
            }
            else if (p_time > m_end) {
                m_part = 0.0f;
                on = false;
            }
            else if (m_length > 0.0f) {
                m_part = (m_end - p_time) / m_length;
            }
            else {
                m_part = 0.0f;
            }
        }
        m_on = on;
        return on;
    }

    float m_length; // 0x00: in seconds; -1 when nothing fades
    float m_end;    // 0x04: -1 until the first step
    float m_part;   // 0x08: what is left, from 1 to 0
    bool m_on;      // 0x0c
};

struct CUnkRamp {
    CUnkRamp(float p_low, float p_high, float p_from, float p_to)
        : m_low(p_low), m_high(p_high), m_from(p_from), m_to(p_to)
    {
    }

    float At(float p_value) const { return Map(p_value, m_low, m_high, m_from, m_to); }
    static float Map(float p_value, float p_low, float p_high, float p_from, float p_to)
    {
        return Between(p_from, p_to, p_value - p_low, p_high - p_low);
    }
    static float Between(float p_from, float p_to, float p_value, float p_range)
    {
        if (p_value <= 0.0f) {
            return p_from;
        }
        if (p_value >= p_range) {
            return p_to;
        }
        float part = p_value / p_range;
        return part * (p_to - p_from) + p_from;
    }

    float m_low;  // 0x00
    float m_high; // 0x04
    float m_from; // 0x08
    float m_to;   // 0x0c
};

struct CUnkFollowState; // road_ground_colour.cpp: the index in it is where the search for the ground starts

// What shows the objects of a level, as far as it is needed here. Of this class only the destructor is there, all other
// places of its vtable (0x00612d9c) hold 0x00557ade; CDaviRaceChunkVizMgr has the real functions (vtable 0x00612aa0).
class CDaviGameLevelVizMgr {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48();
    // vtable+0x4c: 0x004b1110, which passes all this on to 0x004af260 (road_ground_colour.cpp). Finds the ground near a
    // place, and its colour.
    virtual void Unk0x4c(const CUnkTriple3* p_place, CUnkColour4* p_colour, bool* p_flag, CUnkTriple3* p_ground,
        const CUnkFollowState* p_state);
};

struct CUnkLevelSun {
    char m_unk0x00[0x28];
    NiDirectionalLight* m_light; // 0x28
};

struct CUnkLevelView {
    char m_unk0x00[0x08];
    CUnkEngineNode* m_scene; // 0x08
};

struct CUnkLitLevel {
    char m_unk0x00[0x5c];
    CUnkLevelSun* m_sun;            // 0x5c
    CUnkLevelView* m_view;          // 0x60
    CDaviGameLevelVizMgr* m_vizMgr; // 0x64: STRONGLY SUPPORTED, see game_level_constructor.cpp
};

struct CUnkDrawContext {
    float Step() const { return m_step; }

    float m_time; // 0x00
    float m_step; // 0x04
    int m_unk0x08;
    CUnkLitLevel* m_level; // 0x0c
};

struct CUnkLevelEvent;
class CDaviIniFile;

// These files declare the class again, with only what they need of it: tiny_methods3.cpp, small_fills.cpp,
// leaf_methods_thirteen.cpp, medium_passers.cpp, leaf_methods_three.cpp, tree_and_type_steps.cpp and
// deleting_destructors2.cpp.
class CVehicleLighting : public CDaviRC {
public:
    CVehicleLighting(CUnkEngineNode* p_node, const CUnkLevelEvent* p_event, CDaviIniFile* p_file);
    virtual ~CVehicleLighting(); // deleting_destructors2.cpp

    void Unk0x005107e0(const CUnkTriple3& p_colour);                 // tiny_methods3.cpp: sets the darkest colour
    float Unk0x00510810(const float* p_colour) const;                // leaf_methods_thirteen.cpp: the level of a colour
    void Unk0x00510880(const CUnkTriple3& p_colour, float p_level);  // coloured_light.cpp
    void Unk0x00510a20(CUnkTriple3& p_colour, float& p_level) const; // tiny_methods3.cpp: what the light has now
    NiDirectionalLight* Unk0x00510a50(CUnkLitLevel* p_level);
    void Unk0x00510bd0(const CUnkTriple3& p_colour, float p_time); // coloured_light.cpp
    void Unk0x00510cd0(const CUnkFollowState* p_state, const CUnkTriple3* p_place, CUnkDrawContext* p_context);
    void Unk0x00510f10(CUnkDrawContext* p_context);
    void Unk0x00511070(CUnkLitLevel* p_level); // medium_passers.cpp
    // leaf_methods_three.cpp
    void Unk0x005110d0(const CUnkFollowState* p_state, const CUnkTriple3* p_place, CUnkDrawContext* p_context);
    static void CreateSun(CUnkDrawContext* p_context, CDaviIniFile* p_file); // at 0x00511120
    void Unk0x005114f0();                                                    // small_fills.cpp: the values for the night
    void Unk0x00511580(const CUnkLevelEvent* p_event, CDaviIniFile* p_file); // level_light_settings.cpp

    float DarkestSum() const { return m_darkestSum; }
    void SetPlace(const CUnkTriple3& p_place)
    {
        m_place = p_place;
        m_looks = false;
    }

    CDaviRCPtr<CUnkEngineNode> m_node;     // 0x08: LIKELY the vehicle's: 0x00510a50 gives it to the light
    bool m_first;                          // 0x0c: the next colour is the first one and does not fade in
    bool m_looks;                          // 0x0d: the next step looks for the colour, moved or not
    bool m_unk0x0e;                        // 0x0e
    CUnkTriple3 m_place;                   // 0x10: where the last colour was found
    CDaviRCPtr<NiDirectionalLight> m_light; // 0x1c: the light that 0x00510a50 makes
    CUnkTriple3 m_wanted;                  // 0x20
    CUnkTriple3 m_start;                   // 0x2c
    CUnkTriple3 m_colour;                  // 0x38
    float m_wantedLevel;                   // 0x44
    float m_startLevel;                    // 0x48
    CUnkFadeTime m_fade;                   // 0x4c
    bool m_follows;                        // 0x5c: every step looks for the colour
    bool m_fades;                          // 0x5d
    float m_dimmer;                        // 0x60
    float m_maxDimmer;                     // 0x64
    float m_multiply;                      // 0x68
    float m_fadeTime;                      // 0x6c
    CUnkColour4 m_darkest;                 // 0x70
    float m_darkestSum;                    // 0x80
    bool m_quadratic;                      // 0x84
    int m_ambient;                         // 0x88: 0 is that of the sun, 1 the found colour, 2 the fixed one
    bool m_rangeInUse;                     // 0x8c
    CUnkRamp m_range;                      // 0x90
    CUnkTriple3 m_fixed;                   // 0xa0
    float m_vertexColor;                   // 0xac
};

#endif
