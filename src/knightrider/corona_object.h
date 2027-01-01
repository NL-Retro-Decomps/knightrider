#ifndef CORONA_OBJECT_H
#define CORONA_OBJECT_H

// The game object of a corona and the nodes of the scene that it works with. CDaviGameObject, CDaviGameObjectCorona,
// CDaviNiCorona and CDaviRCPtr are the game's names (from its RTTI and its templates); members, functions and the other
// names are ours. CDaviGameState is the game's too, but of another class than the one that has it here, see there.

#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const; // small_vectors.cpp: the sum

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

CUnkTriple3 Unk0x00488920(float p_scale, const CUnkTriple3& p_vector); // small_vectors.cpp: the product

// A rotation of the engine.
struct CUnkTurn {
    CUnkTurn Unk0x005b2c70(const CUnkTurn& p_other) const;       // rotation_results.cpp: the product
    CUnkTriple3 Unk0x005b2e00(const CUnkTriple3& p_point) const; // turns a point

    float m_entry[3][3]; // 0x00
};

// As in particle_system_step.cpp.
struct CUnkPlacing {
    // The place of something that is placed in this one.
    __forceinline CUnkPlacing operator*(const CUnkPlacing& p_own) const
    {
        CUnkPlacing result;
        result.m_scale = m_scale * p_own.m_scale;
        result.m_turn = m_turn.Unk0x005b2c70(p_own.m_turn);
        result.m_place = m_place.Unk0x0047a1a0(Unk0x00488920(m_scale, m_turn.Unk0x005b2e00(p_own.m_place)));
        return result;
    }

    CUnkTurn m_turn;     // 0x00
    CUnkTriple3 m_place; // 0x24
    float m_scale;       // 0x30
};

// The type of an object of the engine.
class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

// A node of the scene. Its release does not mark the count. It is no CDaviGameState (that one, with its table at
// 0x00612d54, derives from CDaviRC): that is the type that the folded functions of pointers to such nodes have in our
// symbols (game_state_tree.cpp). By the RTTI the node of a corona derives from NiAVObject.
// Only a node with others below it has Attach and Detach: the table of CDaviNiCorona (0x0061bad8) ends at +0x98.
class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60
    virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Attach(CDaviGameState* p_child, bool p_unk);           // vtable+0x9c
    virtual CDaviRCPtr<CDaviGameState> Detach(CDaviGameState* p_child); // vtable+0xa0

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    // Updates the node from its parent down, or from itself when it has none.
    void UpdateAll()
    {
        if (m_parent) {
            m_parent->Update(-1.0f, true);
        }
        else {
            Update(-1.0f, true);
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CDaviGameState* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkPlacing m_own; // 0x2c
    char m_unk0x60[0xe0 - 0x60];
};

// A node with nodes below it.
class CUnkCoronaGroup : public CDaviGameState {
public:
    int m_unk0xe0;
    CDaviGameState** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
    unsigned int m_used; // 0xf0
};

// The members are those of NiDirectionalLight in vehicle_lighting.h.
class CUnkCoronaLightNode : public CDaviGameState {
public:
    char m_unk0xe0[0x10c - 0xe0];
    CUnkTriple3 m_diffuse; // 0x10c
};

struct CUnkPlace;

class CUnk0x005ff3e0 {
public:
    void Unk0x005ff3e0(const CUnkPlace& p_place); // passing_on_values.cpp
};

class CUnk0x005ff1e0 {
public:
    void Unk0x005ff1e0(int p_unk); // trivial_methods.cpp
};

struct CUnkSetColour;

// The corona, under the name that it has in colour_setting.cpp, where the three numbers are ints: 0x005ff410 only copies
// them. They are the floats of CUnkInfluence, so SetInfluence below casts both.
class CUnkColourHolder {
public:
    void Unk0x005ff410(int p_which, int p_kind, const CUnkSetColour& p_colour); // colour_setting.cpp
};

// How the view angle or the distance changes a value of the corona: m_quadratic * x * x + m_linear * x + m_constant.
// CONFIRMED by 0x00600080 (corona_quad_sizing.cpp), which adds the part of the angle and that of the distance. They are at
// 0x114 and 0x138 for the size, at 0x120 and 0x144 for the angle of the corona and at 0x12c and 0x150 for the opacity.
struct CUnkInfluence {
    CUnkInfluence() : m_quadratic(0.0f), m_linear(0.0f), m_constant(0.0f) {}

    float m_quadratic; // 0x00
    float m_linear;    // 0x04
    float m_constant;  // 0x08
};

class CUnkSceneParent;
class CUnkShadowOwner;

// corona_construction.cpp has the constructor and all members; the names here come from the settings that 0x004b8eb0
// reads.
class CDaviNiCorona : public CDaviGameState {
public:
    enum Influenced { c_size, c_opacity, c_angle };

    CDaviNiCorona(CUnkSceneParent* p_parent, const char* p_name, CUnkShadowOwner* p_owner);

    void SetPlace(const CUnkTriple3& p_place)
    {
        reinterpret_cast<CUnk0x005ff3e0*>(this)->Unk0x005ff3e0(reinterpret_cast<const CUnkPlace&>(p_place));
    }
    void SetVisibilityTest(int p_test) { reinterpret_cast<CUnk0x005ff1e0*>(this)->Unk0x005ff1e0(p_test); }
    void SetInfluence(bool p_ofAngle, Influenced p_on, const CUnkInfluence& p_influence)
    {
        reinterpret_cast<CUnkColourHolder*>(this)->Unk0x005ff410(
            p_ofAngle, p_on, reinterpret_cast<const CUnkSetColour&>(p_influence));
    }

    float MinSize() const { return m_minSize; }
    void SetMinSize(float p_size) { m_minSize = p_size; }
    float MinOpacity() const { return m_minOpacity; }
    void SetMinOpacity(float p_opacity) { m_minOpacity = p_opacity; }

    char m_unk0xe0[0xf4 - 0xe0];
    CUnkTriple3 m_direction; // 0xf4
    CUnkTriple3 m_colour;    // 0x100
    char m_unk0x10c[0x15c - 0x10c];
    float m_minSize;      // 0x15c
    float m_minOpacity;   // 0x160
    float m_fadeInSpeed;  // 0x164
    float m_fadeOutSpeed; // 0x168
    bool m_on;            // 0x16c
    char m_unk0x16d[0x178 - 0x16d];
    float m_rayCastZBias; // 0x178
    char m_unk0x17c[0x184 - 0x17c];
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

// It declares no destructor: its table has the deleting destructor of CDaviGameObject itself (0x004be6d0).
// VTABLE: KNIGHTRIDER 0x00612f0c
class CDaviGameObjectCorona : public CDaviGameObject {
public:
    CDaviGameObjectCorona(DaviString* p_name, void* p_type, CDaviGameState* p_parent, const DaviString& p_texture,
        CUnkShadowOwner* p_owner)
        : CDaviGameObject(p_name, p_type), m_node(0)
    {
        m_node = new CDaviNiCorona(reinterpret_cast<CUnkSceneParent*>(p_parent), p_texture.Text(), p_owner);
        reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(false);
    }

    void Unk0x004b8eb0(CDaviIniFile* p_file, CUnkCoronaLightNode* p_light, bool* p_removeChildren);

    CDaviNiCorona* m_node; // 0xc4
};

#endif
