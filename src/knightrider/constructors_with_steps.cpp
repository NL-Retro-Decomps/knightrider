// Constructors that go on to fill the object, and a few short steps. CDebugMenuItem, CDebugMenuItemToggleList,
// CVehicleBase, CRaceGameObjectEntity, CRoadNode and C2DShape are the game's names (from its
// RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

class CUnkTextPicker {
public:
    void Unk0x00420f50(const DaviArray<DaviString>& p_texts); // row_refill.cpp
};

class CUnkChoice {
public:
    void Unk0x004210c0(); // leaf_methods_eight.cpp
};

class CDebugMenuItem : public CDaviObjectVirtual {
public:
    CDebugMenuItem(const DaviString& p_text); // held_row_destructors.cpp
    virtual ~CDebugMenuItem();

    char m_unk0x04[0x98 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x0060eff0
class CDebugMenuItemToggleList : public CDebugMenuItem {
public:
    CDebugMenuItemToggleList(const DaviString& p_label, const DaviArray<DaviString>& p_names, int p_current);

    DaviArray<DaviString> m_names; // 0x98
    int m_current;                 // 0xa4
    DaviString m_label;            // 0xa8
};

// FUNCTION: KNIGHTRIDER 0x00420ed0
CDebugMenuItemToggleList::CDebugMenuItemToggleList(const DaviString& p_label, const DaviArray<DaviString>& p_names,
                                                   int p_current)
    : CDebugMenuItem(""), m_current(p_current), m_label(p_label)
{
    reinterpret_cast<CUnkTextPicker*>(this)->Unk0x00420f50(p_names);
    reinterpret_cast<CUnkChoice*>(this)->Unk0x004210c0();
}

class CRaceGameObjectEntity {
public:
    CRaceGameObjectEntity(void* p_unk, void* p_type); // forwarding_constructors_two.cpp
    virtual ~CRaceGameObjectEntity();

    char m_unk0x04[0xd0 - 0x04];
};

class CUnkCameraState {
public:
    char m_unk0x00[0x1c];
};

class CUnkCameraStateWithFlags : public CUnkCameraState {
public:
    CUnkCameraStateWithFlags(); // forwards_by_member.cpp

    int m_unk0x1c;
    bool m_unk0x20;
    bool m_unk0x21;
};

class CUnkBodyState {
public:
    CUnkBodyState(); // body_state_constructors.cpp

    char m_unk0x00[0x158];
};

struct CUnkPair8 {
    CUnkPair8(); // static_arrays.cpp

    int m_unk0x00;
    int m_unk0x04;
};

class CVehicleBase : public CRaceGameObjectEntity {
public:
    CVehicleBase(void* p_unk, void* p_type);
    virtual ~CVehicleBase();
    void Unk0x0050b240(int p_unk0, int p_unk1);

    int m_unk0x0d0;
    CUnkCameraStateWithFlags m_camera; // 0xd4
    CUnkBodyState m_state;             // 0xf8
    CUnkPair8 m_unk0x250;
    DaviArray<int> m_unk0x258;
    DaviArray<int> m_unk0x264;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0050b240
void CVehicleBase::Unk0x0050b240(int p_unk0, int p_unk1)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0050ada0
CVehicleBase::CVehicleBase(void* p_unk, void* p_type) : CRaceGameObjectEntity(p_unk, p_type), m_unk0x0d0(0)
{
    Unk0x0050b240(0, 0);
}

struct CUnkThreeWords;

class CUnkWordsList {
public:
    void Unk0x004822e0(const CUnkThreeWords* p_items, int p_count, bool p_changed); // row_copies.cpp
};

class CUnkNiObject;
class CUnkRtti;

struct CUnkMeshData {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08
    char m_unk0x0a[0x1c - 0x0a];
    const CUnkThreeWords* m_points; // 0x1c
};

struct CUnkMesh {
    char m_unk0x00[0xe8];
    CUnkMeshData* m_data; // 0xe8
};

struct CUnkShapePoint {
    float m_x;
    float m_y;
    float m_z;
};

// The engine's own.
class CUnkBound {
public:
    void Unk0x005b5e60(int p_count, const CUnkShapePoint* p_points);

    char m_unk0x00[0x10];
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005b5e60
// CUnkBound::Unk0x005b5e60

void CUnkBound::Unk0x005b5e60(int p_count, const CUnkShapePoint* p_points)
{
}
#pragma auto_inline(on)

class CUnk0x00482a70 {
public:
    void Unk0x00482a70(); // leaf_methods_timing.cpp
};

class C2DShape {
public:
    C2DShape(); // leaf_constructors.cpp
    virtual ~C2DShape();
    bool Unk0x00482e30(CUnkMesh* p_mesh, bool p_unk);
    bool Unk0x00482c10(CDaviIniFile* p_file);
    void Unk0x00482b10(bool p_free);
    void Unk0x00482640();

    char m_unk0x04[0x24 - 0x04];
    DaviArray<CUnkShapePoint> m_points; // 0x24
    int m_todo;                         // 0x30: a bit for each of the measures to take
    CUnkBound m_bound;                  // 0x34
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00482c10
bool C2DShape::Unk0x00482c10(CDaviIniFile* p_file)
{
    return false;
}

// STUB: KNIGHTRIDER 0x00482640
void C2DShape::Unk0x00482640()
{
}

// Takes the measures that are still to be taken, after which the points can go.
// FUNCTION: KNIGHTRIDER 0x00482b10
void C2DShape::Unk0x00482b10(bool p_free)
{
    if (m_todo & 4) {
        reinterpret_cast<CUnk0x00482a70*>(this)->Unk0x00482a70();
    }
    if (m_todo & 1) {
        Unk0x00482640();
    }
    if (m_todo & 2) {
        m_bound.Unk0x005b5e60(m_points.Count(), &m_points[0]);
    }
    if (p_free) {
        m_points.Clear(true);
    }
    m_todo = 0;
}
#pragma auto_inline(on)

// An object that counts the pointers to it and is deleted without a mark.
class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkChildren;
CUnkNiObject* Unk0x004c5220(const CUnkChildren* p_node); // leaf_methods_eleven.cpp

// VTABLE: KNIGHTRIDER 0x00612c58
class CRoadNode : public CDaviRC {
public:
    CRoadNode(CUnkSceneObject* p_node);
    virtual ~CRoadNode();

    CDaviRCPtr<CUnkSceneObject> m_node; // 0x08
    CUnkMesh* m_mesh;                   // 0x0c
    C2DShape m_shape;                   // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004b3210
CRoadNode::CRoadNode(CUnkSceneObject* p_node)
    : m_node(p_node),
      m_mesh(reinterpret_cast<CUnkMesh*>(Unk0x004c5220(reinterpret_cast<const CUnkChildren*>(p_node))))
{
    if (!m_shape.Unk0x00482e30(m_mesh, true)) {
        CUnkMeshData* data = m_mesh->m_data;
        reinterpret_cast<CUnkWordsList*>(&m_shape)->Unk0x004822e0(data->m_points, data->m_count, false);
        m_shape.Unk0x00482b10(true);
    }
}

struct CUnkReadColour {
    CUnkReadColour() {}

    float r;
    float g;
    float b;
    float a;
};

CUnkReadColour Unk0x0048b8a0(const DaviString& p_text, int p_mode); // leaf_methods_three.cpp

class CUnkColourChange {
public:
    void Unk0x004abfd0(const CUnkReadColour* p_from, CUnkReadColour* p_to);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004abfd0
void CUnkColourChange::Unk0x004abfd0(const CUnkReadColour* p_from, CUnkReadColour* p_to)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004fae20
CUnkReadColour Unk0x004fae20(const DaviString& p_text, CUnkColourChange* p_change)
{
    CUnkReadColour colour;
    colour = Unk0x0048b8a0(p_text, 0);
    if (p_change) {
        p_change->Unk0x004abfd0(&colour, &colour);
    }
    return colour;
}

class CUnkVoiceCurves {
public:
    void Unk0x004d51d0(int p_value, int p_unk, bool p_first, bool p_all, int* p_out); // voice_curve_sampling.cpp

    char m_unk0x00[0xd8];
};

class CUnkFormSound {
public:
    void Unk0x004d3590(int p_unk); // voice_controls.cpp
};

class CUnk0x004d37e0 {
public:
    void Unk0x004d37e0(int p_unk0, int p_unk1, int p_unk2, int p_unk3, int p_unk4, int p_unk5, int p_unk6,
                       int p_unk7); // trivial_methods.cpp
};

class CUnk0x004d3640 {
public:
    void Unk0x004d3640(int p_volume); // leaf_methods_settings.cpp
};

struct CUnkSoundTable {
    char m_unk0x00[0x1c];
    void** m_sounds; // 0x1c

    void* At(int p_index) const { return m_sounds[p_index]; }
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // the sounds, of car_settings.cpp

class CUnkFilterItem {
public:
    void Unk0x004d5a00(int p_index, int p_percent, int p_before, int p_unk0, bool p_unk1);

    void Restart(int p_first, int p_volume)
    {
        CUnkFormSound* sound = static_cast<CUnkFormSound*>(Sound());
        sound->Unk0x004d3590(p_first);
        reinterpret_cast<CUnk0x004d3640*>(sound)->Unk0x004d3640(p_volume);
    }

    void* Sound() const { return reinterpret_cast<CUnkSoundTable*>(g_unk0x0065b5f4)->At(m_sound); }

    CUnkVoiceCurves* m_curves; // 0x00
    char m_unk0x04[0x0c - 0x04];
    bool m_spatial; // 0x0c
    char m_unk0x0d[0x18 - 0x0d];
    int m_sound;  // 0x18
    bool m_ready; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d5a00
void CUnkFilterItem::Unk0x004d5a00(int p_index, int p_percent, int p_before, int p_unk0, bool p_unk1)
{
    if (m_ready) {
        int values[8];
        m_curves[p_index].Unk0x004d51d0(p_percent, p_before, p_unk0 != 0, m_spatial, values);
        if (p_unk1) {
            CUnkFormSound* sound = static_cast<CUnkFormSound*>(Sound());
            sound->Unk0x004d3590(values[0]);
            if (m_spatial) {
                reinterpret_cast<CUnk0x004d37e0*>(sound)->Unk0x004d37e0(1, values[1], values[2], values[3], values[4],
                                                                       values[5], values[6], values[7]);
            }
            else {
                reinterpret_cast<CUnk0x004d3640*>(sound)->Unk0x004d3640(values[7]);
            }
        }
        else {
            CUnkFormSound* sound = static_cast<CUnkFormSound*>(Sound());
            sound->Unk0x004d3590(values[0]);
            reinterpret_cast<CUnk0x004d3640*>(sound)->Unk0x004d3640(values[7]);
        }
    }
}

class CUnkFilterRows {
public:
    void Unk0x004d6240(int p_index, int p_value, int p_unk);

    DaviArray<CUnkFilterItem> m_items; // 0x00
    char m_unk0x0c[0x1c - 0x0c];
    int* m_from; // 0x1c
    char m_unk0x20[0x28 - 0x20];
    int* m_to; // 0x28
    char m_unk0x2c[0x34 - 0x2c];
    int m_on; // 0x34
    bool m_unk0x38;
    int m_percent; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004d6240
void CUnkFilterRows::Unk0x004d6240(int p_index, int p_value, int p_unk)
{
    if (m_on) {
        int from = m_from[p_index];
        int percent = (p_value - from) * 100 / (m_to[p_index] - from);
        if (percent < 0) {
            percent = 0;
        }
        else if (percent > 100) {
            percent = 100;
        }
        for (int i = 0; i < m_items.Count(); i++) {
            m_items[i].Unk0x004d5a00(p_index, percent, m_percent, p_unk, m_unk0x38);
        }
        m_percent = percent;
    }
}

struct CUnkSpot {
    CUnkSpot() {}
    CUnkSpot(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    float m_x;
    float m_y;
    float m_z;
};

inline CUnkSpot SpotAt(float p_y)
{
    return CUnkSpot(0.0f, p_y, 5.0f);
}

class CUnkRoute {
public:
    int Unk0x004cd1c0(const CUnkSpot& p_spot);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004cd1c0
int CUnkRoute::Unk0x004cd1c0(const CUnkSpot& p_spot)
{
    return 0;
}
#pragma auto_inline(on)

class CUnkRouteUser {
public:
    void Unk0x00527880(float p_to, float p_from);

    char m_unk0x00[0x14];
    CUnkRoute* m_route; // 0x14
    CUnkSpot m_from;    // 0x18
    CUnkSpot m_to;      // 0x24
    int m_fromNumber;   // 0x30
    int m_toNumber;     // 0x34
};

// Does not match yet: the original moves the two numbers over the floating-point stack.
// FUNCTION: KNIGHTRIDER 0x00527880
void CUnkRouteUser::Unk0x00527880(float p_to, float p_from)
{
    m_to = SpotAt(p_to);
    m_from = SpotAt(p_from);
    CUnkRoute* route = m_route;
    m_toNumber = route->Unk0x004cd1c0(m_to);
    m_fromNumber = route->Unk0x004cd1c0(m_from);
}

struct CUnkScaled {
    char m_unk0x00[0x28];
    CUnkSpot m_scale; // 0x28
    char m_unk0x34[0x54 - 0x34];
    int m_changes; // 0x54
};

class CUnkScaler {
public:
    void Unk0x0048d460(CUnkScaled* p_target, CUnkSceneObject* p_object);
    int Unk0x0048d2e0(CDaviRCPtr<CUnkSceneObject> p_object);

    char m_unk0x00[0x24];
    CUnkSpot* m_scales; // 0x24
    char m_unk0x28[0x38 - 0x28];
    int m_changes; // 0x38
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0048d2e0
int CUnkScaler::Unk0x0048d2e0(CDaviRCPtr<CUnkSceneObject> p_object)
{
    return -1;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0048d460
void CUnkScaler::Unk0x0048d460(CUnkScaled* p_target, CUnkSceneObject* p_object)
{
    int index = Unk0x0048d2e0(p_object);
    if (index != -1) {
        CUnkSpot scale = p_target->m_scale;
        const CUnkSpot& by = m_scales[index];
        scale.m_x *= by.m_x;
        scale.m_y *= by.m_y;
        scale.m_z *= by.m_z;
        p_target->m_scale = scale;
        p_target->m_changes++;
        m_changes++;
    }
}

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkNiObject* Cast(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkChildRow {
public:
    void Unk0x004b36e0();
    void DropEmptyEnd()
    {
        while (m_size > 0) {
            bool filled = m_items[m_size - 1] != 0;
            if (filled) {
                break;
            }
            m_size--;
        }
    }

    int m_unk0x00;
    CUnkNiObject** m_items; // 0x04
    int m_unk0x08;
    unsigned int m_size; // 0x0c
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b36e0
void CUnkChildRow::Unk0x004b36e0()
{
}
#pragma auto_inline(on)

class CUnkGroup : public CUnkNiObject {
public:
    char m_unk0x04[0xe0 - 0x04];
    CUnkChildRow m_children; // 0xe0
};

// Closes the gaps in the children of a group and of every group below it.
// Does not match yet: the original keeps the test of the last child as a truth value.
// FUNCTION: KNIGHTRIDER 0x00503e70
void Unk0x00503e70(CUnkGroup* p_group)
{
    p_group->m_children.Unk0x004b36e0();
    p_group->m_children.DropEmptyEnd();
    for (unsigned int i = 0; i < p_group->m_children.m_size; i++) {
        CUnkGroup* child = static_cast<CUnkGroup*>(Cast(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065cdb0), p_group->m_children.m_items[i]));
        if (child) {
            Unk0x00503e70(child);
        }
    }
}

class CUnkTextNode;
int Unk0x0048dff0(CUnkTextNode* p_node, bool p_below); // scene_node_texts.cpp

extern CUnkRtti g_unk0x0065ce30; // the type of a text, of leaf_methods_eleven.cpp

class CUnkTagged : public CUnkNiObject {
public:
    char m_unk0x04[0x0c];
    CUnkTagged* m_next; // 0x10
    const char* m_tag;  // 0x14
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the first text
};

// As 0x0048df90 has it.
static inline const char* TextOf(void* p_node)
{
    for (CUnkTagged* node = reinterpret_cast<CUnkTagged*>(static_cast<CUnk0x00530cd0*>(p_node)->Unk0x00530cd0()); node;
         node = node->m_next) {
        CUnkTagged* tagged = static_cast<CUnkTagged*>(Cast(&g_unk0x0065ce30, node));
        if (tagged) {
            return tagged->m_tag ? tagged->m_tag : "";
        }
    }
    return "";
}

// Reads the shape from the text of a mesh, and takes the text off if asked.
// FUNCTION: KNIGHTRIDER 0x00482e30
bool C2DShape::Unk0x00482e30(CUnkMesh* p_mesh, bool p_unk)
{
    const char* text = TextOf(p_mesh);
    if (text) {
        CDaviIniFakeFile file("2DShape", text);
        bool read = Unk0x00482c10(&file);
        if (read && p_unk) {
            Unk0x0048dff0(reinterpret_cast<CUnkTextNode*>(p_mesh), false);
        }
        return read;
    }
    m_todo = -1;
    return false;
}
