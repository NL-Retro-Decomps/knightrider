// Showing a menu window and hiding it. CDaviMenuWindow is the game's name (from its RTTI): its table has this function.
// The other names are ours.

#include "davi_array.h"
#include "menu_object_pointers.h"

class CUnkNiObject;
class CUnkWalkedNode;
struct CUnkWalkPath;

typedef void (*CUnkVisit)(CUnkWalkedNode* p_node, void* p_user, CUnkWalkPath* p_path);

void Unk0x0048dcc0(CUnkWalkedNode* p_node, CUnkVisit p_visit, void* p_user, CUnkWalkPath* p_path); // scene_node_walks.cpp
// leaf_methods_eleven.cpp: turns a node of one type (LIKELY a light) on or off
void Unk0x004a5cc0(CUnkNiObject* p_object, int p_enabled);

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // the same
};

struct CUnkAttachedPtr;
struct CUnkShadowHolder;

// The linker kept one copy of each of these for all rows of such pointers.
template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp
};

template <>
class DaviArray<CUnkShadowHolder> {
public:
    void Remove(int p_index, int p_count); // shadow_entries.cpp
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes what stands for the object

    int m_unk0x00;
    CDaviRC* m_prop; // 0x04
};

class CDaviMenuWindow;

typedef CUnkMenuPtr<CDaviMenuWindow> CUnkWindowPtr;

static inline CDaviRC* ProxyOf(CDaviMenuWindow* p_window)
{
    if (!p_window) {
        return 0;
    }
    CDaviObjectWithRefProp* object = reinterpret_cast<CDaviObjectWithRefProp*>(p_window);
    object->Unk0x004da6b0();
    return object->m_prop;
}

// The open windows of a level, the last one on top.
struct CUnkOpenWindows {
    __forceinline void Add(const CDaviRCPtr<CFixedProperty>& p_window)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_window));
        m_count++;
    }
    void Remove(int p_index, int p_count)
    {
        reinterpret_cast<DaviArray<CUnkShadowHolder>*>(this)->Remove(p_index, p_count);
    }

    CUnkWindowPtr* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

// LIKELY the game's CDaviMenuLevel (menu_level_end.cpp).
struct CUnkWindowLevel {
    char m_unk0x00[0x80];
    CUnkOpenWindows m_windows; // 0x80
};

class CDaviMenuWindow {
public:
    void Unk0x004a5a30(bool p_show); // vtable+0x4c, not declared virtual here

    void* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x34];
    CUnkWindowLevel* m_level; // 0x34
    char m_unk0x38[0x94 - 0x38];
    bool m_hasNode; // 0x94
    void* m_node;   // 0x98
};

// The function at +0x4c of the table 0x00612564. Turns nodes of the window on or off: only those of the type 0x0065ce40,
// LIKELY lights (sun_factory.cpp); 0x004a5cc0 sets their byte at 0xe0 and leaves other nodes alone. Then adds the
// window to the open ones of its level or takes it out.
// FUNCTION: KNIGHTRIDER 0x004a5a30
void CDaviMenuWindow::Unk0x004a5a30(bool p_show)
{
    Unk0x0048dcc0(static_cast<CUnkWalkedNode*>(Node()), reinterpret_cast<CUnkVisit>(Unk0x004a5cc0),
                  reinterpret_cast<void*>(p_show), 0);
    static_cast<CUnkSceneNode*>(Node())->Unk0x0056af70(0.0f, true);
    static_cast<CUnkSceneNodeTimer*>(Node())->Unk0x0056b1f0();
    static_cast<CUnkSceneNodeTimer*>(Node())->Unk0x0056b5b0();
    if (p_show) {
        CUnkMenuPtrCounting<CDaviMenuWindow> self(ProxyOf(this));
        m_level->m_windows.Add(self.m_proxy);
    }
    else {
        CUnkWindowPtr self(ProxyOf(this));
        CUnkOpenWindows* windows = &m_level->m_windows;
        for (int i = 0; i < windows->m_count; i++) {
            CDaviMenuWindow* open = windows->m_items[i].GetByCall();
            if (open == self.GetByCall()) {
                windows->Remove(i, 1);
                break;
            }
        }
    }
}
