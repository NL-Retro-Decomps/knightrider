// The part of the screen that marks the targets. CAppCameraPropertyStaticTargetView and its CLocator are the game's names
// (from its RTTI) and the names of the settings are too; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "hud_parts.h"

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0
extern int* g_unk0x00659444;        // leaf_methods_elements.cpp: the engine's camera
extern bool g_unk0x00659394;        // leaf_methods_seven.cpp: whether the settings were read

// The same bytes as the structures of these names in float_structs.cpp and zeroed_globals_split.cpp.
struct CUnkFloatPair {
    float m_a;
    float m_b;
};

struct CUnkFour {
    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// The sizes of the two pictures, in parts of the screen. LIKELY static members of the view: only 0x00407970 and the
// initialisers 0x00407470 and 0x004074b0 use them.
extern CUnkFloatPair g_unk0x006593c8; // float_structs.cpp: of the first picture
extern CUnkFloatPair g_unk0x00659400; // of the second picture

// What all locators use (LIKELY static members of CLocator): 0x00408d60 reads these six.
extern CUnkFloatPair g_unk0x006590e0; // the first size again
extern CUnkFloatPair g_unk0x00659288; // the second size again
extern CUnkFour g_unk0x006590d0;      // zeroed_globals_split.cpp: "RimColorLocked"
extern CUnkFour g_unk0x00659318;      // "RimColorUnlocked"
extern CUnkFour g_unk0x00659308;      // "PlaneColorLocked"
extern CUnkFour g_unk0x00659138;      // "PlaneColorUnlocked"

// A picture of the engine. Its class is NiSourceTexture: 0x00596dd0 gives it the table 0x0061a9ec, as the maker that is
// registered under that name does (0x00597190, loader_registrations.cpp).
class CUnkHudPicture {
public:
    virtual ~CUnkHudPicture();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual unsigned int Width();  // vtable+0x2c
    virtual unsigned int Height(); // vtable+0x30
};

struct CUnkPictureWishes;
extern CUnkPictureWishes g_unk0x0065cfa0;                                             // hud_picture_making.cpp
CUnkHudPicture* Unk0x00596dd0(const char* p_path, const CUnkPictureWishes& p_wishes); // the engine's

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

// The camera of the locators, and their pictures.
class CUnkCounted0x00408320 {
public:
    virtual ~CUnkCounted0x00408320();

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }

    int m_refs; // 0x04
};

// static_pointers_408320.cpp
class CUnkStatics0x00408320 {
public:
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x00659114; // the camera
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590ec; // the first picture
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590cc; // the second picture
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk); // small_families.cpp: one of the numbers
};

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkPlacedNode {
    char m_unk0x00[0x84];
    CUnkTriple3 m_worldPlace; // 0x84
};

struct CUnkScriptSceneObject {
    CUnkPlacedNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode;         // 0x94
    CUnkPlacedNode* m_node; // 0x98
};

// As in kitt_target_scanning.cpp.
struct CUnkScriptTarget {
    char m_unk0x00[0x08];
    CUnkScriptSceneObject* m_object; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
    bool m_scannable; // 0x24
    bool m_active;    // 0x25
    bool m_done;      // 0x26
};

class CUnkScriptTargets {
public:
    char m_unk0x00[0x08];
    CUnkScriptTarget** m_items; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x14 - 0x10];
    int m_current; // 0x14
};

// The vehicle, with the members of kitt_target_guiding.cpp.
struct CUnkTargetVehicle {
    char m_unk0x00[0x404];
    bool m_alongRoad; // 0x404
    char m_unk0x405[0x498 - 0x405];
    CUnkScriptTargets* m_targets; // 0x498
};

// The linker kept one copy of equal functions: the reserving of row_growth_and_walks.cpp, the copy (0x004b4340) and the
// assignment (0x0043b5a0) of a counted pointer, and the end of a row of them.
class CUnkRowObject;
class CDaviGameState;
class CFixedProperty;

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    CFixedProperty* m_object;
};

void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

struct CUnkScreenCamera;

// leaf_methods_seven.cpp has the constructor, camera_row_destructors.cpp the destructor.
class CAppCameraPropertyStaticTargetView : public CDaviCameraPropertyStatic {
public:
    // The mark of one target.
    class CLocator : public CDaviRC {
    public:
        CLocator(); // 0x00408540
        virtual ~CLocator();

        // 0x00408d60
        void Unk0x00408d60(const CUnkPanelPoint& p_place, const CUnkPanelPoint& p_size, bool p_current, bool p_scannable,
            bool p_visible, bool p_show, const CUnkStepInfo* p_info);

        // Gives all locators what they use. That this is a function was found by trying: without it the camera is read
        // later.
        static void SetUp(CUnkCounted0x00408320* p_camera, CUnkHudPicture* p_tracking, CUnkHudPicture* p_arrow,
            const CUnkFloatPair& p_trackingSize, const CUnkFloatPair& p_arrowSize, const CUnkColour& p_rimLocked,
            const CUnkColour& p_rimUnlocked, const CUnkColour& p_planeLocked, const CUnkColour& p_planeUnlocked)
        {
            g_unk0x006590e0 = p_trackingSize;
            g_unk0x00659288 = p_arrowSize;
            CUnkStatics0x00408320::s_unk0x00659114 = p_camera;
            reinterpret_cast<CUnk0x00517f80*>(&CUnkStatics0x00408320::s_unk0x006590ec)
                ->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_tracking));
            reinterpret_cast<CUnk0x00517f80*>(&CUnkStatics0x00408320::s_unk0x006590cc)
                ->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_arrow));
            g_unk0x006590d0 = reinterpret_cast<const CUnkFour&>(p_rimLocked);
            g_unk0x00659318 = reinterpret_cast<const CUnkFour&>(p_rimUnlocked);
            g_unk0x00659308 = reinterpret_cast<const CUnkFour&>(p_planeLocked);
            g_unk0x00659138 = reinterpret_cast<const CUnkFour&>(p_planeUnlocked);
        }

        char m_unk0x08[0x2c - 0x08];
    };

    class Locators {
    public:
        __forceinline void Add(const CDaviRCPtr<CLocator>& p_item)
        {
            if (m_count + 1 > m_capacity) {
                // Written out, as in race_chunk_construction.cpp.
                int capacity = m_count + (m_count > 1 ? m_count : 1);
                if (capacity > 0x1fffffff) {
                    capacity = 0x1fffffff;
                }
                reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(capacity);
            }
            new (m_items + m_count)
                CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
            m_count++;
        }
        __forceinline void Remove(int p_index)
        {
            CDaviRCPtr<CFixedProperty>* to = reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items) + p_index;
            CDaviRCPtr<CFixedProperty>* end = reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items) + m_count;
            CDaviRCPtr<CFixedProperty>* from = reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items) + p_index + 1;
            for (; from != end; from++) {
                *to = *from;
                to++;
            }
            Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count) - 1,
                reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items + m_count));
            m_count--;
        }

        CDaviRCPtr<CLocator>* m_items; // 0x00
        int m_count;                   // 0x04
        int m_capacity;                // 0x08
    };

    CAppCameraPropertyStaticTargetView();
    virtual ~CAppCameraPropertyStaticTargetView();
    void Unk0x00407970(const CUnkStepInfo* p_info);

    // Where a place of the world is on the screen, and whether that is visible.
    bool Unk0x004077e0(
        const CUnkScreenCamera* p_camera, const CUnkTriple3& p_point, float& p_x, float& p_y); // camera_screen_point.cpp

    CUnkTargetVehicle* Vehicle(const CUnkStepInfo* p_info)
    {
        return reinterpret_cast<CUnkTargetVehicle*>(Unk0x004076e0(const_cast<CUnkStepInfo*>(p_info)));
    }

    int m_unk0x0c;
    CUnkCounted0x00408320* m_camera; // 0x10
    Locators m_locators;             // 0x14
    int m_unk0x20;
    int m_unk0x24;
    int m_current; // 0x28: the target that was chosen in the last step
    float m_shown; // 0x2c: how far its mark has come from the middle of the screen, 0 to 1
};

// A number between two others.
static inline float Part(float p_from, float p_to, float p_part)
{
    return (p_to - p_from) * p_part + p_from;
}

// The first time: reads from the section "HUD_TargetView" two pictures and four colours for the locators. Then, in every
// step: there is one locator for each target. That of a target that was just chosen starts in the middle of the screen, as
// large as the screen, and gets to its place in LIKELY half a second (m_delta is LIKELY in seconds). The places are cut off,
// towards zero, to whole points of the screen.
// FUNCTION: KNIGHTRIDER 0x00407970
void CAppCameraPropertyStaticTargetView::Unk0x00407970(const CUnkStepInfo* p_info)
{
    CUnkHudRenderer* renderer = p_info->Application()->m_renderer;
    if (!g_unk0x00659394) {
        CDaviSettingList* settings = p_info->Settings();
        CDaviSettingCategory* category = settings->Unk0x004dc210("HUD_TargetView");
        DaviString trackingName = category->Unk0x004dca10("TargetTrackingTGA", "TargetTracking.tga")->Unk0x004dd850();
        DaviString arrowName = category->Unk0x004dca10("TargetArrowTGA", "TargetArrow.tga")->Unk0x004dd850();
        CUnk0x004dd880* value =
            reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("RimColorUnlocked", "0,0.5,0,1"));
        CUnkColour rimUnlocked(
            value->Unk0x004dd880(0), value->Unk0x004dd880(1), value->Unk0x004dd880(2), value->Unk0x004dd880(3));
        value = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("RimColorLocked", "0,1,0,1"));
        CUnkColour rimLocked(
            value->Unk0x004dd880(0), value->Unk0x004dd880(1), value->Unk0x004dd880(2), value->Unk0x004dd880(3));
        value = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("PlaneColorUnlocked", "0,0,0,0"));
        CUnkColour planeUnlocked(
            value->Unk0x004dd880(0), value->Unk0x004dd880(1), value->Unk0x004dd880(2), value->Unk0x004dd880(3));
        value = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("PlaneColorLocked", "0,0.3,0,0.7"));
        CUnkColour planeLocked(
            value->Unk0x004dd880(0), value->Unk0x004dd880(1), value->Unk0x004dd880(2), value->Unk0x004dd880(3));
        reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

        // As in the original, the two pictures are used without a test, although 0x00596dd0 can give 0 (0x00596f70).
        DaviString path;
        path = reinterpret_cast<CUnk0x004844c0*>(p_info->Application())->Unk0x004844c0(trackingName, "bitmaps");
        CUnkHudPicture* tracking = Unk0x00596dd0(path.Text(), g_unk0x0065cfa0);
        g_unk0x006593c8.m_a = static_cast<float>(tracking->Width()) / static_cast<float>(renderer->Width());
        g_unk0x006593c8.m_b = static_cast<float>(tracking->Height()) / static_cast<float>(renderer->Height());
        path = reinterpret_cast<CUnk0x004844c0*>(p_info->Application())->Unk0x004844c0(arrowName, "bitmaps");
        CUnkHudPicture* arrow = Unk0x00596dd0(path.Text(), g_unk0x0065cfa0);
        g_unk0x00659400.m_a = static_cast<float>(arrow->Width()) / static_cast<float>(renderer->Width());
        g_unk0x00659400.m_b = static_cast<float>(arrow->Height()) / static_cast<float>(renderer->Height());

        CLocator::SetUp(m_camera, tracking, arrow, g_unk0x006593c8, g_unk0x00659400, rimLocked, rimUnlocked, planeLocked,
            planeUnlocked);
        g_unk0x00659394 = true;
    }

    CUnkScriptTargets* targets = Vehicle(p_info)->m_targets;
    int i;
    for (i = m_locators.m_count; i < targets->m_count; i++) {
        m_locators.Add(new CLocator);
    }
    for (i = targets->m_count; i < m_locators.m_count;) {
        m_locators.Remove(i);
    }

    int* camera = g_unk0x00659444;
    if (m_current != targets->m_current) {
        m_current = targets->m_current;
        if (targets->m_current >= 0) {
            m_shown = 0.0f;
        }
    }
    if (m_shown > g_unk0x0060e420) {
        m_shown = 1.0f;
    }
    for (i = 0; i < m_locators.m_count; i++) {
        // As in the original, the place is read even when Node() gives 0 (0x00407fe0).
        CUnkTriple3 world = targets->m_items[i]->m_object->Node()->m_worldPlace;
        bool alongRoad = false;
        if (i == m_current && Vehicle(p_info)->m_alongRoad) {
            alongRoad = true;
        }
        CUnkPanelPoint place;
        bool visible = Unk0x004077e0(reinterpret_cast<const CUnkScreenCamera*>(camera), world, place.m_x, place.m_y);
        CUnkPanelPoint size = reinterpret_cast<const CUnkPanelPoint&>(g_unk0x006593c8);
        float shown = i == m_current ? m_shown : g_unk0x0060e420;
        if (visible) {
            place.m_x = Part(0.5f, place.m_x, shown);
            place.m_y = Part(0.5f, place.m_y, shown);
            size.m_x = Part(g_unk0x0060e420, size.m_x, shown);
            size.m_y = Part(g_unk0x0060e420, size.m_y, shown);
        }
        place.m_x = static_cast<float>(static_cast<int>(renderer->Width() * place.m_x)) / renderer->Width();
        place.m_y = static_cast<float>(static_cast<int>(renderer->Height() * place.m_y)) / renderer->Height();
        CUnkScriptTarget* target = targets->m_items[i];
        m_locators.m_items[i]->Unk0x00408d60(place, size, i == m_current, target->m_scannable, visible,
            target->m_active && target->m_done && !alongRoad, p_info);
    }
    m_shown += p_info->m_delta * 2.0f;
}
