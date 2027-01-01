// How the part of the screen that shows the chosen target gets its scene and its texts.
// CAppCameraPropertyStaticTargetInspect, CDaviNiScene and CDaviNiCamera are the game's names (from its RTTI) and the names
// of the settings are too; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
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

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// The pointer of a camera to what draws for it. Its release is a call.
struct CUnkRendererPointer {
    void operator=(CUnkHudRenderer* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    CUnkHudRenderer* m_object; // 0x00
};

// The engine's camera.
class CUnkEngineCamera : public CUnkPlainCounted {
public:
    void SetPort(const CUnkScreenRect& p_port) { m_port = p_port; }

    char m_unk0x08[0x16c - 0x08];
    CUnkScreenRect m_port; // 0x16c
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnkRendererPointer m_renderer; // 0x1b0
};

// A camera of a scene.
class CDaviNiCamera : public CDaviRC {
public:
    CUnkEngineCamera* m_camera; // 0x08
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

// The root of a scene, a node of the engine.
class CUnkSceneGroup : public CUnkPlainCounted {
public:
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(), V38(), V3c(),
        V40(), V44(), V48(), V4c();
    virtual CUnkPlainCounted* Find(const char* p_name); // vtable+0x50
    virtual void V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78(), V7c(), V80(), V84(), V88(), V8c(),
        V90(), V94(), V98();
    virtual void Attach(CUnkPlainCounted* p_child, int p_unk); // vtable+0x9c

    // Found by trying: without this step the argument is made before the node is read.
    void Carry(CUnkPlainCounted* p_property) { m_properties.Unk0x0043b270(p_property); }

    char m_unk0x08[0xbc - 0x08];
    CUnkCarriedSet m_properties; // 0xbc
};

// The engine's node, under the name that maker_factory_methods.cpp gives its constructor.
class CUnkMarkerNode : public CUnkPlainCounted {
public:
    CUnkMarkerNode(); // 0x00580770

    char m_unk0x08[0x110 - 0x08];
};

class NiNode;

// The pointer whose constructor is a call.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();

    NiNode* m_object;
};

class CUnk0x00406bf0 {
public:
    int Unk0x00406bf0(); // trivial_methods.cpp: the node of a scene
};

int Unk0x00406c00(CDaviRCPtr<NiNode> p_node, int p_unk0, bool p_unk1); // node_iterators.cpp

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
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

// The property for the depth buffer; effect_depth_settings.cpp says what the two bits are.
class CUnkPropertyA : public CUnkNiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        SetWrite();
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
    void ClearTest() { m_flags &= ~1; }
    void SetWrite() { m_flags |= 2; }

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

// A counted pointer that can also take another object with a call for the deleting of the old one. The original has both
// kinds for the same type: m_name (0x00406605) has the call, m_distanceLabel (0x00406746) has it in place. LIKELY the
// compiler chose, and the source of the original was the same for both.
template <class T>
struct CUnkHudPointer {
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }
    void SetByCall(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            static_cast<CUnkDeletedByCall*>(static_cast<CDaviRC*>(m_object))->Release();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};

// camera_static_constructors.cpp has the constructor.
class CAppCameraPropertyStaticTargetInspect : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticTargetInspect();
    virtual ~CAppCameraPropertyStaticTargetInspect();
    void Unk0x00406020(const CUnkStepInfo* p_info);

    bool m_started; // 0x0c
    int m_unk0x10;
    CDaviNiScene m_scene;                    // 0x14
    CDaviRCPtr<CUnkPlainCounted> m_node;     // 0x44: a new node in the scene
    CDaviRCPtr<CUnkPlainCounted> m_progress; // 0x48: what is called "ProgressBar" in the scene
    int m_unk0x4c;
    CDaviRCPtr<CUnkEngineCamera> m_camera; // 0x50
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    int m_unk0x60;
    CUnkHudPointer<CUnkFontLine> m_name;          // 0x64
    CUnkHudPointer<CUnkFontLine> m_distanceLabel; // 0x68
    CUnkHudPointer<CUnkFontLine> m_distanceValue; // 0x6c
    CUnkHudPointer<CUnkFontLine> m_action;        // 0x70
    int m_unk0x74;
};

// The first time: reads the section "HUD_TargetInspector", loads the scene and gives its first camera the part of the
// screen of the settings, puts a new node in the scene, and makes four empty texts of one colour. The scene is drawn
// without looking at the depth buffer.
// FUNCTION: KNIGHTRIDER 0x00406020
void CAppCameraPropertyStaticTargetInspect::Unk0x00406020(const CUnkStepInfo* p_info)
{
    if (!m_started) {
        // Written out, and not with p_info->Settings(): found by trying, the helper exchanges two registers.
        CUnkMenuFonts* owner = p_info->m_application;
        CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_TargetInspector");
        CDaviSettingInfo* value = category->Unk0x004dca10("MainViewPort", "0.05,0.297,0.95,0.712");
        CUnkScreenRect port(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        value = category->Unk0x004dca10("NamePosition", "0.05,0.927");
        CUnkPanelPoint namePlace;
        namePlace = CUnkPanelPoint(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat());
        value = category->Unk0x004dca10("DistanceLabelPosition", "0.05,0.677");
        CUnkPanelPoint labelPlace;
        labelPlace = CUnkPanelPoint(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat());
        value = category->Unk0x004dca10("DistanceValuePosition", "0.05,0.647");
        CUnkPanelPoint valuePlace;
        valuePlace = CUnkPanelPoint(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat());
        value = category->Unk0x004dca10("ActionPosition", "0.05,0.740");
        CUnkPanelPoint actionPlace;
        actionPlace = CUnkPanelPoint(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat());
        DaviString file = category->Unk0x004dca10("SceneNif", "inspect_window.nif")->Unk0x004dd850();
        value = category->Unk0x004dca10("TextColor", "0.1,0.8,0.1,0.7");
        CUnkColour colour(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
            value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());
        DaviString fontName = category->Unk0x004dca10("FontName", "Headache")->Unk0x004dd850();
        float size = category->Unk0x004dca10("FontSize", "1")->Unk0x004dd850().ToFloat();
        float valueSize = category->Unk0x004dca10("DistanceValueFontSize", "1")->Unk0x004dd850().ToFloat();
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        // As in the original, a failed load is not noticed: the result is ignored and camera 0 is read at once. The 1 is
        // LIKELY a flag, not a pointer; see overlay_scene_loading.cpp and sky_box_scene_loading.cpp.
        DaviString error;
        m_scene.Unk0x0048a290(reinterpret_cast<CUnk0x004844c0*>(p_info->Application())->Unk0x004844c0(file, "nif"),
            error, reinterpret_cast<void*>(1));
        m_camera = m_scene.m_user.m_cameras[0]->m_camera;
        m_camera->m_renderer = p_info->Application()->m_renderer;
        m_camera->SetPort(port);
        m_node = new CUnkMarkerNode;
        m_scene.m_scene->Attach(m_node.Get(), 0);
        m_progress = m_scene.m_scene->Find("ProgressBar");

        CDaviRCPtr<CUnkMenuFont> font = p_info->Application()->Unk0x00484510(fontName);
        if (!font.Get()) {
            CUnkMenuFonts* application = p_info->Application();
            reinterpret_cast<CUnkHudPointer<CUnkMenuFont>&>(font).SetByCall(reinterpret_cast<CUnkMenuFont*>(
                application->m_rows.Unk0x00486f70(fontName + ".ini", application)));
        }
        m_name.SetByCall(new CUnkFontLine(1));
        {
            DaviString text("");
            m_name->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                namePlace, 0, size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_name->SetColour(colour);
        m_distanceLabel = new CUnkFontLine(1);
        {
            DaviString text("");
            m_distanceLabel->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                labelPlace, 0, size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_distanceLabel->SetColour(colour);
        m_distanceValue = new CUnkFontLine(1);
        {
            DaviString text("");
            m_distanceValue->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                valuePlace, 0, valueSize, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_distanceValue->SetColour(colour);
        m_action = new CUnkFontLine(1);
        {
            DaviString text("");
            m_action->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font),
                actionPlace, 0, size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
                CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
        }
        m_action->SetColour(colour);

        // 11 is the kind of the property for the depth buffer (effect_depth_settings.cpp). What the call does with it is
        // not settled.
        Unk0x00406c00(reinterpret_cast<NiNode*>(reinterpret_cast<CUnk0x00406bf0*>(&m_scene)->Unk0x00406bf0()), 11, true);
        CUnkDepthPointer depth(new CUnkPropertyA);
        depth.m_object->ClearTest();
        depth.m_object->SetWrite();
        m_scene.m_scene->Carry(reinterpret_cast<CUnkPlainCounted*>(depth.m_object));
        reinterpret_cast<CUnkSceneNodeTimer*>(m_scene.m_scene.Get())->Unk0x0056b1f0();
        m_started = true;
    }
}
