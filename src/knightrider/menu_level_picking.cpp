// The object that a menu level has at 0xa0 (its purpose is unknown), or else the control that the mouse points at.
// CDaviGameObject, CDaviMenuControl and CDaviMenuMouse are the game's names (from its RTTI); members, functions and the
// other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_string.h"
#include "menu_object_pointers.h"
#include "node_pointer.h"

struct CUnkPoint3 {
    CUnkPoint3() {}

    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkDirection {
    float Unk0x00402ed0(); // leaf_methods_eight.cpp: makes the length one
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: one pointer less
};

struct CUnkPickNode {
    char m_unk0x00[0x18];
    CUnkPickNode* m_parent; // 0x18
    char m_unk0x1c[0x84 - 0x1c];
    CUnkPoint3 m_place; // 0x84: in the world
};

struct CUnkPickCamera {
    CUnkPickCamera(CUnkPickNode* p_node) : m_node(reinterpret_cast<NiNode*>(p_node)) {}
    ~CUnkPickCamera()
    {
        if (m_node.m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_node.m_object)->Unk0x00403d90();
        }
    }
    CUnkPickNode* operator->() const { return reinterpret_cast<CUnkPickNode*>(m_node.m_object); }

    CDaviRCPtr<NiNode> m_node; // 0x00
};

struct CUnkCameraItem {
    char m_unk0x00[8];
    CUnkPickNode* m_camera; // 0x08
};

class CLeaf0x00485c40 {
public:
    int Unk0x00485c40(); // leaf_getters_50.cpp: the chosen item
};

// Rows of cameras, one of which is chosen.
struct CUnkCameraRows {
    CUnkPickNode* Camera()
    {
        return reinterpret_cast<CUnkCameraItem*>(reinterpret_cast<CLeaf0x00485c40*>(this)->Unk0x00485c40())->m_camera;
    }

    char m_unk0x00[0x14];
};

// The game's CDaviMenuMouse, as far as it is needed here (menu_mouse_settings.cpp has the cursor at 0xe0 too).
struct CUnkPickMouse {
    char m_unk0x00[0xc8];
    CUnkCameraRows m_cameras; // 0xc8
    char m_unk0xdc[0xe0 - 0xdc];
    CUnkPickNode* m_cursor; // 0xe0
};

// The game's CDaviMenuWindow, as far as it is needed here.
struct CUnkPickWindow {
    CUnkPickNode* Node() const { return m_hasNode ? m_node : 0; }
    CUnkPickCamera Camera() { return CUnkPickCamera(m_cameras.Camera()); }

    char m_unk0x00[0x94];
    bool m_hasNode;       // 0x94
    CUnkPickNode* m_node; // 0x98
    char m_unk0x9c[0x264 - 0x9c];
    CUnkCameraRows m_cameras; // 0x264
};

// The pointer to a window, whose release is the call of CDaviRC::Release.
struct CUnkPickWindowPtr {
    CUnkPickWindowPtr(const CUnkPickWindowPtr& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkPickWindowPtr()
    {
        if (m_proxy) {
            CUnkPointedAt* object = m_proxy->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(1);
                }
            }
        }
        if (m_proxy) {
            reinterpret_cast<CDaviRC*>(m_proxy)->Release();
        }
    }
    CUnkPickWindow* operator->() const { return reinterpret_cast<CUnkPickWindow*>(m_proxy->m_object); }

    CUnkPointedProxy* m_proxy; // 0x00
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: holds it

    CUnkPlain* m_object;
};

struct CUnkPickRecord {
    CUnkPickNode* Node() const { return m_node ? m_node : m_hit->m_parent; }

    CUnkPickNode* m_hit;  // 0x00
    CUnkPickNode* m_node; // 0x04
};

struct CUnkPickRecords {
    int m_unk0x00;
    CUnkPickRecord** m_items; // 0x04
    int m_room;               // 0x08
    unsigned int m_size;      // 0x0c
};

// The engine's search for what lies on a line: it takes a place, a direction and whether to keep the old records.
// SPECULATIVE: NiPick, a name that the program does not have. The same object as CUnkLevelScene in menu_level_end.cpp.
class CUnkPick {
public:
    bool Unk0x0058d500(const CUnkPoint3& p_origin, const CUnkPoint3& p_direction, bool p_append);

    char m_unk0x00[0x14];
    CUnk0x00517f80 m_root;     // 0x14
    CUnkPickRecords m_records; // 0x18
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviMenuControl : public CDaviGameObject {};

class CUnkNode;
void* Unk0x004bac50(CUnkNode* p_node);  // leaf_methods_three.cpp: the object that belongs to a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text of a node

// The game's CDaviMenuControl: 0x0049f140 returns what the cast to that class gives.
class CUnkPageItem;

// The game's CDaviMenuMouseLevel, with the mouse at 0x80 (menu_mouse_factory.cpp): the constructor of the menu level
// makes one for 0x94 (0x0049e67d calls 0x004a0da0, menu_mouse_level.cpp). CUnkPageWindow in
// menu_level_pointed_object.cpp and menu_state_forwards.cpp is this object, the one in page_window.cpp is not.
struct CUnkPickMouseLevel {
    char m_unk0x00[0x80];
    CUnkMenuPtr<CUnkPickMouse> m_mouse; // 0x80
};

// LIKELY the game's CDaviMenuLevel (menu_level_end.cpp), as in menu_level_pointed_object.cpp.
struct CUnkPageView {
    CUnkPageItem* Unk0x0049f140();

    CUnkPickWindowPtr& Top() { return m_windows[m_count - 1]; }

    char m_unk0x00[0x80];
    CUnkPickWindowPtr* m_windows; // 0x80: the open windows, the last one on top
    int m_count;                  // 0x84
    char m_unk0x88[0x94 - 0x88];
    CUnkPickMouseLevel* m_mouseLevel; // 0x94
    char m_unk0x98[0x9c - 0x98];
    DaviString m_name;                 // 0x9c: the text of the node that was found
    CUnkMenuPtr<CUnkPageItem> m_holds; // 0xa0: purpose unknown
    CUnkPick* m_pick;                  // 0xa4
};

// The object at 0xa0 when there is one. Otherwise the control that the mouse points at: the search goes from the camera
// of the top window in the direction from the camera of the mouse to its cursor, through what is below the node of that
// window. It gives the control of the node that was found, or of the nearest one above it that has a control.
// LIKELY "dmmTransparant" in the text of a node marks one to look through. That does not work in the original: it takes
// the first record every time, and not the one that `i` counts, so such a node in front gives no control at all.
// FUNCTION: KNIGHTRIDER 0x0049f140
CUnkPageItem* CUnkPageView::Unk0x0049f140()
{
    if (!m_holds.IsEmpty()) {
        return m_holds.Get();
    }
    if (m_mouseLevel && m_count > 0) {
        CUnkMenuPtr<CUnkPickMouse>& held = m_mouseLevel->m_mouse;
        CUnkPickMouse* mouse = !held.IsEmpty() ? held.GetByCall() : 0;
        if (mouse) {
            CUnkPickNode* camera = mouse->m_cameras.Camera();
            CUnkPickNode* cursor = mouse->m_cursor;
            CUnkPoint3 origin = camera->m_place;
            CUnkPoint3 direction = cursor->m_place.Unk0x00402e80(origin);
            reinterpret_cast<CUnkDirection*>(&direction)->Unk0x00402ed0();
            origin = CUnkPickWindowPtr(Top())->Camera()->m_place;
            m_pick->m_root.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(CUnkPickWindowPtr(Top())->Node()));
            if (m_pick->Unk0x0058d500(origin, direction, false)) {
                CUnkPickRecords* records = &m_pick->m_records;
                for (unsigned int i = 0; i < records->m_size; i++) {
                    CUnkPickNode* node = records->m_items[0]->Node();
                    {
                        DaviString text = Unk0x0048df10(node);
                        m_name = text;
                    }
                    if (m_name.FindNoCase("dmmTransparant", 0) != -1) {
                        continue;
                    }
                    while (node) {
                        CDaviGameObject* object =
                            static_cast<CDaviGameObject*>(Unk0x004bac50(reinterpret_cast<CUnkNode*>(node)));
                        CDaviMenuControl* control = dynamic_cast<CDaviMenuControl*>(object);
                        if (control) {
                            return reinterpret_cast<CUnkPageItem*>(control);
                        }
                        node = node->m_parent;
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
