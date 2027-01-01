// How the part of the screen about KITT gets its scene: "KittDash.nif" or "KittInfo.nif", unless the settings name another.
// The names of the CApp, CDavi and CDGO classes, CFixedProperty and NiNode are the game's (from its RTTI) and the names of
// the settings are too; the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "hud_parts.h"

struct CameraTargetState;
class CDaviObjectRefProp;
class NiNode;

class CUnkHeldCar {
public:
    virtual void Delete(int p_flags);
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: how many others hold it
};

// What stands for a game object.
class CFixedProperty : public CDaviRC {
public:
    CUnkHeldCar* m_object; // 0x08
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object; // 0x00
};

// What Unk0x004da710 gives: its end also ends an object that nothing else uses. Without the local that
// camera_target_of_kitt.cpp has for the count: found by trying.
struct CUnkCarPtr {
    __forceinline ~CUnkCarPtr()
    {
        if (m_ref.m_object && m_ref.m_object->m_object) {
            CUnkHeldCar* object = m_ref.m_object->m_object;
            if (reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_ref;
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

typedef CUnkCarPtr (CDaviObjectWithRefProp::*CUnkGetCarPtr)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

// A reference that keeps a thing for as long as it lives.
struct CUnkKeptRef {
    CUnkKeptRef(const CDaviRCPtr<CFixedProperty>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkKeptRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CFixedProperty* m_object; // 0x00
};

// The release in place, with a call for the deleting.
class CUnkDeletedByCall : public CDaviRC {
public:
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

// A pointer to a game object, through what stands for it.
struct CUnkObjectHold {
    __forceinline void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            if (m_held) {
                static_cast<CUnkDeletedByCall*>(static_cast<CDaviRC*>(m_held))->Release();
            }
            m_held = 0;
        }
        else {
            CUnkKeptRef found(
                (p_object->*reinterpret_cast<CUnkGetCarPtr>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_object));
        }
    }

    CFixedProperty* m_held; // 0x00
};

// The pointer whose constructor is a call.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

// game_level_constructor.cpp has the members.
class CDaviGameLevel : public CUnkInPlace {
public:
    CDaviGameLevel(bool p_physics, CDaviRCPtr<NiNode> p_vizMgr, int p_unused);
    virtual ~CDaviGameLevel();

    char m_unk0x08[0x80 - 0x08];
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk); // strip_and_sun_makers.cpp: starts every type of the level
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4d60(int p_unk); // keyed_action_dropping.cpp
};

class CDGOOverlayElementAnimableType {
public:
    CDGOOverlayElementAnimableType(); // named_type_constructors2.cpp

    char m_unk0x00[0x34];
};

class CDGOOverlayElementAnimableTextType {
public:
    CDGOOverlayElementAnimableTextType(); // named_type_constructors2.cpp

    char m_unk0x00[0x34];
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// STRONGLY SUPPORTED: the engine's camera. 0x0041c2a0 puts it at 0x10 of the controller, and scene_camera_making.cpp has
// the same part of the screen at 0x16c of it.
struct CUnkOverlayCamera {
    void SetPort(const CUnkScreenRect& p_port) { m_port = p_port; }

    char m_unk0x00[0x16c];
    CUnkScreenRect m_port; // 0x16c
};

// base_derived_constructors.cpp has the constructor and the other members. Its base CAppOverlayController is left out here;
// 0x10 and 0x20 are members of that base.
class CAppOverlayControllerKittInfo : public CUnkInPlace {
public:
    CAppOverlayControllerKittInfo(int p_level);
    virtual ~CAppOverlayControllerKittInfo();
    // 0x0041c6f0: loads the scene through 0x0041c2a0, and keeps its elements by name.
    virtual void V04(const DaviString& p_path, const CUnkStepInfo* p_info);

    char m_unk0x08[0x10 - 0x08];
    CUnkOverlayCamera* m_camera; // 0x10
    char m_unk0x14[0x20 - 0x14];
    CUnkObjectHold m_car; // 0x20
    char m_unk0x24[0x84 - 0x24];
};

class CUnkCarCamera {
public:
    CameraTargetState* Unk0x00406cb0(void* p_context); // camera_target_of_kitt.cpp: the vehicle
};

// camera_static_constructors.cpp has the constructor.
class CAppCameraPropertyStaticKittInfo : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKittInfo(int p_kind);
    virtual ~CAppCameraPropertyStaticKittInfo();

private:
    // private, and with an int, as the caller 0x00404aa0 declares it in camera_property_static.cpp. It is a CUnkStepInfo*.
    void Unk0x00404510(int p_info);

    bool m_started;                                         // 0x0c
    CUnkObjectHold m_car;                                   // 0x10
    int m_kind;                                             // 0x14: 0 for the settings "..Info", 1 for "..Dash"
    CDaviRCPtr<CDaviGameLevel> m_level;                     // 0x18
    CDaviRCPtr<CAppOverlayControllerKittInfo> m_controller; // 0x1c
};

// The first time: reads from the section "HUD_KittInfo" a font, a part of the screen and the file of a scene, which depend
// on the kind. It makes a level of its own and a controller, which gets the path of the file, the part of the screen for
// its camera, and the vehicle. The font is loaded when the application does not have it, but is not used here.
// FUNCTION: KNIGHTRIDER 0x00404510
void CAppCameraPropertyStaticKittInfo::Unk0x00404510(int p_info)
{
    const CUnkStepInfo* info = reinterpret_cast<const CUnkStepInfo*>(p_info);
    if (!m_started) {
        CUnkScreenRect port;
        DaviString file;
        CDaviSettingList* settings = info->Settings();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_KittInfo");
        DaviString fontName = category->Unk0x004dca10("FontName", "Headache")->Unk0x004dd850();
        CDaviRCPtr<CUnkMenuFont> font = info->Application()->Unk0x00484510(fontName);
        if (!font.Get()) {
            CUnkMenuFonts* application = info->Application();
            application->m_rows.Unk0x00486f70(fontName + ".ini", application);
            font = info->Application()->Unk0x00484510(fontName);
        }
        switch (m_kind) {
        case 1: {
            CDaviSettingInfo* value = category->Unk0x004dca10("ViewPortDash", "0,1,1,0");
            port = CUnkScreenRect(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
                value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
            file = category->Unk0x004dca10("NifFileDash", "KittDash.nif")->Unk0x004dd850();
            break;
        }
        case 0: {
            CDaviSettingInfo* value = category->Unk0x004dca10("ViewPortInfo", "0.8,0.99,0.2,0");
            port = CUnkScreenRect(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
                value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
            file = category->Unk0x004dca10("NifFileInfo", "KittInfo.nif")->Unk0x004dd850();
            break;
        }
        }
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        DaviString path = reinterpret_cast<CUnk0x004844c0*>(info->Application())->Unk0x004844c0(file, "nif");
        m_level = new CDaviGameLevel(false, CDaviRCPtr<NiNode>(0), 0);
        reinterpret_cast<CUnkItemSink*>(m_level.Get())
            ->Unk0x004b5470(reinterpret_cast<int>(new CDGOOverlayElementAnimableType));
        reinterpret_cast<CUnkItemSink*>(m_level.Get())
            ->Unk0x004b5470(reinterpret_cast<int>(new CDGOOverlayElementAnimableTextType));
        reinterpret_cast<CUnkInitializer*>(m_level.Get())->Unk0x004b4b80(reinterpret_cast<void*>(p_info));
        m_controller = new CAppOverlayControllerKittInfo(reinterpret_cast<int>(m_level.Get()));
        m_controller->V04(path, info);
        m_controller->m_camera->SetPort(port);
        m_controller->m_car.Set(reinterpret_cast<CDaviObjectWithRefProp*>(
            reinterpret_cast<CUnkCarCamera*>(this)->Unk0x00406cb0(reinterpret_cast<void*>(p_info))));
        reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->Unk0x004b4d60(p_info);
        m_started = true;
    }
}
