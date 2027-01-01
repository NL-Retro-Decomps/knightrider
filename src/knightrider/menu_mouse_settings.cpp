// What the menu's mouse takes from the ini file: its cursor and the nodes that it uses. CDaviMenuMouse is the game's
// name (from its RTTI); members, functions and the other names are ours. The members are named after the keys.

#include "davi_setting.h"
#include "menu_object_pointers.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: one pointer less
};

// A node of the scene.
class CUnkMouseNode {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    virtual void V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c(), V40(), V44(), V48(), V4c();
    virtual CUnkMouseNode* Find(const char* p_name); // vtable+0x50: the node with the name

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
    void AddRef() { m_refs++; }
    void ReleaseByCall() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            // The test that `delete this` makes; the original has it (0x004a09ac).
            if (this) {
                Delete(1);
            }
        }
    }

    int m_refs; // 0x04
};

static inline CUnkMouseNode* AsGroup(CUnkMouseNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

// A counted pointer to a node. LIKELY the game has one assignment for all three nodes. In 0x004a0780 the release of the
// old node is a call for the first two and in place for the last one, hence the two forms here.
struct CUnkMouseNodePtr {
    __forceinline void SetByCall(CUnkMouseNode* p_node)
    {
        if (p_node) {
            p_node->AddRef();
        }
        if (m_object) {
            m_object->ReleaseByCall();
        }
        m_object = p_node;
    }
    __forceinline void Set(CUnkMouseNode* p_node)
    {
        if (p_node) {
            p_node->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_node;
    }

    CUnkMouseNode* m_object; // 0x00
};

class CUnkEnginePointer;

class CUnkPictureHolder {
public:
    void Unk0x00493920(CUnkEnginePointer p_picture); // cast_getters.cpp
};

// The same with the copy that the original calls for the argument (0x004b4340).
typedef void (CUnkPictureHolder::*CUnkSetPicture)(CDaviRCPtr<CDaviGameState> p_picture);

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

class CLeaf0x004a0650 {
public:
    CDaviRCPtr<CDaviRC> Unk0x004a0650() const; // leaf_getters_100b.cpp: the animations
};

// The same with the release that the original calls for the result (0x0043b940).
typedef CDaviRCPtr<CFixedProperty> (CLeaf0x004a0650::*CUnkGetAnimations)() const;

class CDaviMenuMouse {
public:
    void Unk0x004a09d0(const DaviString& p_name); // widget_z_menu_mouse_constructor.cpp: changes the cursor
    void Unk0x004a0780(CDaviSettingCategory* p_settings);

    CUnkMouseNode* Node() const { return m_hasNode ? m_node : 0; }
    CUnkMouseNode* FindGroup(const DaviString& p_name) const { return AsGroup(Node()->Find(p_name.Text())); }

    // Takes the node and hands it to the animations of the mouse.
    __forceinline void SetCursorNode(CUnkMouseNode* p_node)
    {
        m_cursorNode.SetByCall(p_node);
        if (m_cursorNode.m_object) {
            (reinterpret_cast<CUnkPictureHolder*>(
                 reinterpret_cast<CUnk0x004a6b10*>(
                     &(reinterpret_cast<CLeaf0x004a0650*>(this)->*reinterpret_cast<CUnkGetAnimations>(
                         &CLeaf0x004a0650::Unk0x004a0650))())
                     ->Unk0x004a6b10())
                 ->*reinterpret_cast<CUnkSetPicture>(&CUnkPictureHolder::Unk0x00493920))(
                reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(m_cursorNode));
        }
    }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkMouseNode* m_node; // 0x98
    char m_unk0x9c[0xe0 - 0x9c];
    CUnkMouseNodePtr m_cursorNode; // 0xe0: "CursorNode"
    char m_unk0xe4[0xf0 - 0xe4];
    CUnkMouseNodePtr m_xAxis; // 0xf0: "XAxis"
    CUnkMouseNodePtr m_yAxis; // 0xf4: "YAxis"
};

// The function at +0x40 of the table 0x00612370; not declared virtual here.
// FUNCTION: KNIGHTRIDER 0x004a0780
void CDaviMenuMouse::Unk0x004a0780(CDaviSettingCategory* p_settings)
{
    Unk0x004a09d0(p_settings->Unk0x004dca10("Cursor", "Default")->Unk0x004dd850());
    SetCursorNode(FindGroup(p_settings->Unk0x004dca10("CursorNode", "none")->Unk0x004dd850()));
    m_xAxis.SetByCall(FindGroup(p_settings->Unk0x004dca10("XAxis", "none")->Unk0x004dd850()));
    m_yAxis.Set(FindGroup(p_settings->Unk0x004dca10("YAxis", "none")->Unk0x004dd850()));
}
