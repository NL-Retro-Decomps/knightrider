// How the small map in the corner of the screen gets its scene. CAppCameraPropertyStaticMiniMap, CTargetVisual,
// CDaviNiScene and CDaviNiCamera are the game's names (from its RTTI) and the names of the settings are too; the other
// names are ours.
//
// mini_map.h describes the same class for the files that place and make its marks, with only what those need: no base, and
// plain pointers. This file needs the base and the counted pointers, so it has a description of its own and cannot include
// that header. CTargetVisual has the base CDaviRC there and CUnkInPlace here: the same layout, but 0x00433810 lets go of the
// old mark in place.

#define DAVI_RC_CALLS_RELEASE
#include "davi_memory.h"
#include "hud_parts.h"
#include "ni_scene.h"

// A counted object of the engine: its release does not mark the count before the deleting.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkMatrix33 {
    float m_entry[3][3];
};

extern CUnkTriple3 g_unk0x0065ce60;  // small_vectors.cpp: the zero vector
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

extern float g_unk0x00648e3c; // leaf_methods_three.cpp: a camera never sees things nearer than this
extern float g_unk0x00648e40; // and not nearer than the far distance divided by this

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    CUnkPlain* m_object;
};

// What a camera sees: the sides of its view and how near and far.
struct CUnkViewFrustum {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
    float m_near;
    float m_far;
};

// The engine's camera, as in leaf_methods_three.cpp and scene_camera_making.cpp.
class CUnkViewCamera : public CUnkPlainCounted {
public:
    void Unk0x00571270(); // leaf_methods_three.cpp
    void SetPort(const CUnkScreenRect& p_port) { m_port = p_port; }
    void SetFrustum(const CUnkViewFrustum& p_frustum)
    {
        m_frustum.m_left = p_frustum.m_left;
        m_frustum.m_right = p_frustum.m_right;
        m_frustum.m_top = p_frustum.m_top;
        m_frustum.m_bottom = p_frustum.m_bottom;
        m_frustum.m_near = p_frustum.m_near;
        m_frustum.m_far = p_frustum.m_far;
    }

    char m_unk0x08[0x154 - 0x08];
    CUnkViewFrustum m_frustum; // 0x154
    CUnkScreenRect m_port;     // 0x16c
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnk0x00517f80 m_renderer; // 0x1b0
};

// A camera of a scene.
class CDaviNiCamera : public CDaviRC {
public:
    CUnkViewCamera* m_camera; // 0x08
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0();
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// What the engine gives back of a property that it takes off, as in property_remover.cpp.
class CUnkEnginePtr {
public:
    CUnkEnginePtr(const CUnkEnginePtr& p_other);
    ~CUnkEnginePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineObject* m_object; // 0x00
};

class CUnkSceneObject {
public:
    CUnkEnginePtr Unk0x0056aed0(int p_type); // the engine's: takes the property of a kind off
};

// A node of the engine with others under it, such as the root of a scene.
class CUnkSceneGroup : public CUnkPlainCounted {
public:
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(), V38(), V3c(),
        V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(),
        V80(), V84(), V88(), V8c(), V90(), V94(), V98();
    virtual void Attach(CUnkPlainCounted* p_child, int p_unk); // vtable+0x9c

    void SetPlace(const CUnkTriple3& p_place) { m_place = p_place; }
    void SetTurn(const CUnkMatrix33& p_turn) { m_turn = p_turn; }
    void Carry(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x08[0x2c - 0x08];
    CUnkMatrix33 m_turn; // 0x2c
    CUnkTriple3 m_place; // 0x50
    char m_unk0x5c[0xbc - 0x5c];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xbd[0x110 - 0xbd];
};

// A new node, under the name that maker_factory_methods.cpp gives its constructor.
class CUnkMarkerNode : public CUnkSceneGroup {
public:
    CUnkMarkerNode(); // 0x00580770
};

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

// The property for the depth buffer, kind 11; effect_depth_settings.cpp says what the two bits are.
class CUnkPropertyA : public CUnkNiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
    void ClearBoth() { m_flags &= ~3; }

    int m_unk0x18; // 0x18
};

// The counted pointer to the property.
struct CUnkDepthPointer {
    CUnkDepthPointer(CUnkPropertyA* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkDepthPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPropertyA* m_object; // 0x00
};

// A reader of scene files, of the engine, as in scene_file_loading.cpp.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkPlainCounted** m_objects; // 0x54
    char m_unk0x58[0x98 - 0x58];
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the address of the member at 0x0c
};

// An entry of a list with numbers, as in custom_traffic_making.cpp.
class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x1c - 0x08];
    CUnk0x00530cd0* m_track; // 0x1c: LIKELY of a race (custom_traffic_making.cpp finds the track with it)
    int m_unk0x20;
    CUnk0x0043fcc0* m_map; // 0x24: of a track, the file with the map
};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp

    // Found by trying: without this step in between the registers differ.
    CUnkMissionData* Find(int p_id) { return Unk0x0043fc80(p_id).Get(); }
};

// What the application knows about the race that is chosen, as in custom_traffic_making.cpp.
struct CUnkRaceChoice {
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_races; // 0x20
    char m_unk0x24[0x30 - 0x24];
    CUnk0x0043fc80* m_tracks; // 0x30
    char m_unk0x34[0x8c - 0x34];
    int m_race; // 0x8c
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path

    char m_unk0x00[0x3ac];
    CUnkRaceChoice* m_choice; // 0x3ac
};

static inline CUnk0x004844c0* Paths(const CUnkStepInfo* p_info)
{
    return reinterpret_cast<CUnk0x004844c0*>(p_info->Application());
}

class CUnkHudPicture;
struct CUnkPictureWishes;
extern CUnkPictureWishes g_unk0x0065cfa0;                                             // hud_picture_making.cpp
CUnkHudPicture* Unk0x00596dd0(const char* p_path, const CUnkPictureWishes& p_wishes); // the engine's

class CUnkCounted;

// camera_static_constructors.cpp has the constructor.
class CAppCameraPropertyStaticMiniMap : public CDaviCameraPropertyStatic {
public:
    // The mark of one target, or of the vehicle.
    class CTargetVisual : public CUnkInPlace {
    public:
        CTargetVisual(CUnkCounted* p_object); // tiny_methods.cpp

        CUnkCounted* m_object; // 0x08
    };

    CAppCameraPropertyStaticMiniMap();
    virtual ~CAppCameraPropertyStaticMiniMap();
    void Unk0x00433810(const CUnkStepInfo* p_info); // slot 1 of the table 0x0060f988; here it is not virtual
    CUnkCounted* Unk0x00434330(); // mini_map_mark_making.cpp

    bool m_started;                          // 0x0c
    void* m_car;                             // 0x10
    CDaviRCPtr<CTargetVisual> m_ownVisual;   // 0x14: the mark of the vehicle
    CDaviNiScene m_scene;                    // 0x18
    CDaviRCPtr<CUnkViewCamera> m_camera;     // 0x48
    CDaviRCPtr<CUnkMarkerNode> m_cameraNode; // 0x4c
    CDaviRCPtr<CUnkPlainCounted> m_map;      // 0x50: the scene with the map of the track
    int m_visuals[3];                        // 0x54: the row of marks (items, count, capacity), not used here
    float m_size;                            // 0x60
    CUnkColour m_chosen;                     // 0x64
    CUnkColour m_colour;                     // 0x74
    CDaviRCPtr<CUnkPlainCounted> m_picture;  // 0x84
};

// The first time: reads the section "HUD_MiniMap", loads the picture of a mark, the scene of the map and the map of the
// track, and hangs the first camera of the scene under a new node. The camera gets the part of the screen of the settings
// and sees up to 20000 units far. The scene is drawn without the depth buffer. At the end the vehicle gets its mark.
// FUNCTION: KNIGHTRIDER 0x00433810
void CAppCameraPropertyStaticMiniMap::Unk0x00433810(const CUnkStepInfo* p_info)
{
    if (!m_started) {
        // Written out, as in hud_target_inspector_start.cpp.
        CUnkMenuFonts* owner = p_info->m_application;
        CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_MiniMap");
        CDaviSettingInfo* value = category->Unk0x004dca10("ViewPort", "0.01,0.30,0.69,0.40");
        CUnkScreenRect port(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        DaviString file = category->Unk0x004dca10("SceneNif", "minimap_window.nif")->Unk0x004dd850();
        DaviString pictureName = category->Unk0x004dca10("TargetTexture", "minimap_target.tga")->Unk0x004dd850();
        value = category->Unk0x004dca10("TargetColorSelected", "0.2,1,0.2,1");
        m_chosen = CUnkColour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        value = category->Unk0x004dca10("TargetColorNotSelected", "0.1,0.5,0.1,1");
        m_colour = CUnkColour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        CUnkRaceChoice* choice = Paths(p_info)->m_choice;
        int track = choice->m_races->Find(choice->m_race)->m_track->Unk0x00530cd0();
        DaviString mapName = *static_cast<DaviString*>(
            Paths(p_info)->m_choice->m_tracks->Find(track)->m_map->Unk0x0043fcc0());
        DaviString mapPath = Paths(p_info)->Unk0x004844c0(mapName, "nif");
        m_picture = reinterpret_cast<CUnkPlainCounted*>(
            Unk0x00596dd0(Paths(p_info)->Unk0x004844c0(pictureName, "bitmaps").Text(), g_unk0x0065cfa0));

        // As in the original, a failed load is not noticed: the result is ignored and camera 0 is read at once. The 1 is
        // LIKELY a flag, not a pointer; see overlay_scene_loading.cpp and sky_box_scene_loading.cpp.
        DaviString error;
        m_scene.Unk0x0048a290(Paths(p_info)->Unk0x004844c0(file, "nif"), error, reinterpret_cast<void*>(1));
        m_camera = m_scene.m_user.m_cameras[0]->m_camera;
        m_camera->m_renderer.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_info->Application()->m_renderer));
        m_camera->SetPort(port);
        {
            CUnkViewFrustum frustum = m_camera->m_frustum;
            frustum.m_far = 20000.0f;
            float nearest = frustum.m_near;
            float least = frustum.m_far / g_unk0x00648e40;
            if (frustum.m_near < least) {
                nearest = least;
            }
            if (nearest < g_unk0x00648e3c) {
                nearest = g_unk0x00648e3c;
            }
            frustum.m_near = nearest;
            CUnkViewCamera* camera = m_camera.Get();
            camera->SetFrustum(frustum);
            camera->Unk0x00571270();
        }
        m_cameraNode = new CUnkMarkerNode;
        m_cameraNode->Attach(m_camera.Get(), 0);
        m_scene.m_scene->Attach(m_cameraNode.Get(), 0);
        m_cameraNode->SetPlace(g_unk0x0065ce60);
        m_cameraNode->SetTurn(g_unk0x0065cee0);

        // Here too a failed load is not noticed: object 0 is read whatever the reading gave.
        CUnkStream stream;
        stream.Unk0x0059a450(mapPath.Text());
        m_map = stream.m_objects[0];
        reinterpret_cast<CUnkSceneNode*>(m_map.Get())->Unk0x0056af70(0.0f, true);
        m_scene.m_scene->Attach(m_map.Get(), 0);

        CUnkDepthPointer depth(new CUnkPropertyA);
        depth.m_object->ClearBoth();
        reinterpret_cast<CUnkSceneObject*>(m_scene.m_scene.Get())->Unk0x0056aed0(11);
        m_scene.m_scene->Carry(reinterpret_cast<CUnkPlainCounted*>(depth.m_object));
        reinterpret_cast<CUnkSceneNodeTimer*>(m_scene.m_scene.Get())->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(m_scene.m_scene.Get())->Unk0x0056b5b0();
        reinterpret_cast<CUnkSceneNode*>(m_scene.m_scene.Get())->Unk0x0056af70(0.0f, true);
        m_ownVisual = new CTargetVisual(Unk0x00434330());
        m_started = true;
    }
}

// The engine's, here without its code: with its name the calls of it pair.
// LIBRARY: KNIGHTRIDER 0x005997f0
// CUnkStream::~CUnkStream

#pragma auto_inline(off)
CUnkStream::~CUnkStream()
{
}
