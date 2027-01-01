// The state that builds a menu window: it finds the node of the window, makes a tree of the controls below it, and then
// makes the controls themselves, ten in each step. CDaviMenuStateCreateWindow, CDaviMenuControlTreeNode,
// CDaviMenuControlType, CDaviMenuWindow, CDaviGameObjectType, CDaviGameState, CDaviIniFakeFile, CDaviRC and CDaviRCPtr
// are the game's names (from its RTTI); members, functions and the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"
#include "shared_bases.h"

class CUnkStepRtti {
public:
    const char* m_name;           // 0x00
    const CUnkStepRtti* m_parent; // 0x04
};

class CUnk0x0051e0a0;

extern int g_unk0x0065cdb0;            // the type of a group, of name_links.cpp
extern CUnk0x0051e0a0 g_unk0x0065aa18; // the type CDaviMenuWindow, of name_links.cpp

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text of the node's file

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

// A node of the scene. Of its members only those that a group has are used.
class CUnkWalkedNode {
public:
    virtual void Unk0x00();
    virtual const CUnkStepRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkStepRtti* rtti = GetRtti(); rtti; rtti = rtti->m_parent) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkWalkedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

inline CUnkWalkedNode* Cast(const void* p_rtti, CUnkWalkedNode* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

// The same, with a call for the question.
inline CUnkWalkedNode* CastByCall(const void* p_rtti, CUnkWalkedNode* p_object)
{
    return p_object
        ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(static_cast<const CUnkWalked*>(p_rtti)) ? p_object
                                                                                                          : 0)
        : 0;
}

class CUnkTypeCheck {
public:
    bool Unk0x004a2e40(void* p_node); // vehicle_type_check.cpp: is it a window of the wanted type
};

class CUnkNodeFinder {
public:
    CUnkWalkedNode* Unk0x004a2f10(CUnkWalkedNode* p_node); // node_of_kind_finding.cpp: the same, also below it
};

class NiNode;

// The counted pointer to a node, whose constructor is a call (leaf_getters_100c.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

// The same for the constructor of a tree node, which has this name for it in leaf_constructors_two.cpp. The linker folds
// the constructor into that of CDaviRCPtr<NiNode>.
class CUnkRef {
public:
    CUnkRef(CUnkWalkedNode* p_node) : m_object(p_node)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    CUnkWalkedNode* m_object;
};

class CUnkStepShape;

// An item of the tree: what a menu control is made from, and then the control. The constructor (0x004a25b0) is in
// leaf_constructors_two.cpp, which has int for three of its parameters. They are pointers: the item above this one,
// the settings of the node (a CDaviIniFakeFile, which the item owns: 0x004a2620 deletes it) and the type of the
// control.
class CDaviMenuControlTreeNode {
public:
    CDaviMenuControlTreeNode(int p_parent, CUnkRef p_node, int p_file, int p_type, DaviString p_name);
    virtual ~CDaviMenuControlTreeNode();

    CUnkWalkedNode* m_node;             // 0x04: counted
    CDaviIniFakeFile* m_file;           // 0x08
    CDaviGameObjectType* m_type;        // 0x0c
    DaviString m_name;                  // 0x10
    CUnkStepShape* m_control;           // 0x14: made by 0x004a2680, which also gives it the control of m_parent
    CDaviMenuControlTreeNode* m_parent; // 0x18
};

// The growth as the original has it in place.
template <>
__forceinline int DaviArray<CDaviMenuControlTreeNode*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type with this name
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CDaviGameState;

class CFixedProperty;

// The counted pointer whose copy is a call (0x004b4340). The linker folded these copies into one; CDaviGameState is the
// type that it has in our symbols (game_state_tree.cpp). Without a release, which the classes below add.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    bool operator!=(const CDaviGameState* p_other) const { return m_object != p_other; }

    CDaviGameState* m_object;
};

// The one whose release is a call (0x0043b940), under the name it has in ini_file_system.cpp.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* operator->() const { return m_object; }

    CFixedProperty* m_object;
};

class CUnkStateMaker {
public:
    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third);
};

// For the constructor of the argument, which is a call here.
typedef void* (CUnkStateMaker::*CUnkMakeObject)(CDaviRCPtr<NiNode>, int, int, int);

// GLOBAL: KNIGHTRIDER 0x00633a80
// ??_R0?AVCDaviMenuControlType@@@8

class CUnkHeld : public CDaviRC {
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp: goes to another step
};

// Where the state writes what it does: the game's CDaviNiTextWindow, for which see screen_bitmap_form.cpp. It has the name
// here that the callee 0x0048bf90 has in camera_property_static.cpp.
class CUnkEventLines {
public:
    virtual ~CUnkEventLines();

    void Unk0x0048bf90(const DaviString& p_line); // camera_property_static.cpp

    // As CDaviRC::Release, with DeleteThis put in place.
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Three ways to hold it for a moment. They differ only in which calls the original has in place.
class CUnkLinesByCall : public CDaviRCPtr<CDaviGameState> {
public:
    __forceinline CUnkLinesByCall(const CDaviRCPtr<CDaviGameState>& p_lines) : CDaviRCPtr<CDaviGameState>(p_lines) {}
    __forceinline ~CUnkLinesByCall()
    {
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->CDaviRCPtr<CFixedProperty>::~CDaviRCPtr();
    }
};

class CUnkLinesDeleting : public CDaviRCPtr<CDaviGameState> {
public:
    __forceinline CUnkLinesDeleting(const CDaviRCPtr<CDaviGameState>& p_lines) : CDaviRCPtr<CDaviGameState>(p_lines) {}
    __forceinline ~CUnkLinesDeleting()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }
};

class CUnkLinesInPlace : public CDaviRCPtr<CDaviGameState> {
public:
    __forceinline CUnkLinesInPlace(const CDaviRCPtr<CDaviGameState>& p_lines) : CDaviRCPtr<CDaviGameState>(p_lines) {}
    __forceinline ~CUnkLinesInPlace()
    {
        if (m_object) {
            Get()->Release();
        }
    }

    CUnkEventLines* Get() const { return reinterpret_cast<CUnkEventLines*>(m_object); }
};

class CLeaf0x004177e0 {
public:
    CDaviRCPtr<CDaviRC> Unk0x004177e0() const; // leaf_getters_100b.cpp: m_lines
};

// For the release of the result, which is a call here.
typedef CDaviRCPtr<CFixedProperty> (CLeaf0x004177e0::*CUnkGetLines)() const;

// What a step of the state is given. 0x004a2680 and the types of game objects get m_unk0x08. 0x004a5340 fills it with two
// floats and this int from its own argument: LIKELY the time of a frame and one value more.
struct CUnkTextInfo {
    char m_unk0x00[0x08];
    int m_unk0x08; // 0x08
};

// CDaviMenuControlTreeNode, under the name that it has for this callee in kind_and_state_steps.cpp.
class CUnkTextPart {
public:
    void Unk0x004a2680(const CUnkTextInfo* p_info, CDaviRCPtr<CDaviRC> p_unk); // kind_and_state_steps.cpp
};

class CLeaf0x004a6a80 {
public:
    int* Unk0x004a6a80(int p_index); // leaf_getters_50.cpp: the item of a row
};

// A control, as far as it is used here.
class CUnkStepShape {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual const CUnkStepRtti* GetRtti() const; // vtable+0x3c
    virtual void V40();
    virtual void V44();
    virtual void Unk0x48(); // vtable+0x48

    bool IsKindOf(const CUnkStepRtti* p_rtti) const
    {
        for (const CUnkStepRtti* rtti = GetRtti(); rtti; rtti = rtti->m_parent) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

struct CUnkStepPart {
    char m_unk0x00[8];
    CUnkStepShape* m_shape; // 0x08
};

// The window, CDaviMenuWindow: the code below checks that it is one.
class CUnkStepGroup : public CUnkStepShape {
public:
    char m_unk0x04[0x218];
    CUnkStepPart** m_parts; // 0x21c
    int m_count;            // 0x220
};

class CUnkStepThrough {
public:
    void Unk0x004a2d80(const CUnkTextInfo* p_info); // row_step_through.cpp: makes the next control
};

struct CUnkLevelScene {
    char m_unk0x00[0x08];
    CUnkWalkedNode* m_root; // 0x08
};

class CUnkMenuLevel : public CDaviRC {
public:
    char m_unk0x08[0x60 - 0x08];
    CUnkLevelScene* m_scene; // 0x60
};

class CDaviGameState : public CDaviRC {
public:
    char m_unk0x08[0x10 - 0x08];
    int m_step;  // 0x10: STRONGLY SUPPORTED, 0x004be8a0 sets it and 0x004a3080 switches on it
    bool m_done; // 0x14: LIKELY, 0x004a2d80 sets it at its end
    char m_unk0x15[0x28 - 0x15];
};

// game_state_constructors.cpp has the constructor, the destructor and the table, and a declaration of its own with the same
// names of members. One header for both was tried: 0x004a2850 then no longer matches (91.2%). Why is not known.
class CDaviMenuStateCreateWindow : public CDaviGameState {
public:
    // In the original this overrides a function of CDaviGameState, which is empty there (0x004b9a60).
    virtual void Unk0x004a3080(const CUnkTextInfo* p_info); // vtable+0x04

    void Unk0x004a2850(const CUnkTextInfo* p_info);
    void Unk0x004a2ae0(CDaviMenuControlTreeNode* p_parent, CUnkWalkedNode* p_node, const CUnkTextInfo* p_info);
    void Unk0x004a31d0(const CUnkTextInfo* p_info);

    // Writes a line, if there is anything to write it to. In the original LIKELY one function for both.
    __forceinline void LogByCall(const DaviString& p_text)
    {
        if (CUnkLinesByCall(m_lines) != 0) {
            CUnkGetLines get = reinterpret_cast<CUnkGetLines>(&CLeaf0x004177e0::Unk0x004177e0);
            reinterpret_cast<CUnkEventLines*>((reinterpret_cast<CLeaf0x004177e0*>(this)->*get)().operator->())
                ->Unk0x0048bf90(p_text);
        }
    }
    __forceinline void Log(const DaviString& p_text)
    {
        if (CUnkLinesDeleting(m_lines) != 0) {
            CUnkLinesInPlace(m_lines).Get()->Unk0x0048bf90(p_text);
        }
    }

    CUnkWalkedNode* FindWindow(CUnkWalkedNode* p_root)
    {
        if (reinterpret_cast<CUnkTypeCheck*>(this)->Unk0x004a2e40(p_root)) {
            return p_root;
        }
        for (unsigned int i = 0; i < p_root->m_size; i++) {
            CUnkWalkedNode* child = p_root->m_children[i];
            if (child && child->IsKindOf(&g_unk0x0065cdb0)) {
                CUnkWalkedNode* found =
                    reinterpret_cast<CUnkNodeFinder*>(this)->Unk0x004a2f10(CastByCall(&g_unk0x0065cdb0, child));
                if (found) {
                    return found;
                }
            }
        }
        return 0;
    }

    void DeleteTree()
    {
        for (int i = 0; i < m_tree.Count(); i++) {
            delete m_tree[i];
        }
        m_tree.Clear(false);
    }

    // The names are inferred from the use here and in 0x004a2d80.
    CDaviRCPtr<CUnkMenuLevel> m_level;           // 0x28: LIKELY the level that the window is made in
    DaviArray<CDaviMenuControlTreeNode*> m_tree; // 0x2c
    CDaviRCPtr<CDaviGameState> m_lines;          // 0x38: where it writes lines
    CDaviGameObjectType* m_type;                 // 0x3c: of the window, LIKELY a CDaviMenuWindowType (0x004a5340)
    CUnkStepGroup* m_window;                     // 0x40
    int m_count;                                 // 0x44: of the tree
    int m_next;                                  // 0x48: the item whose control 0x004a2d80 makes next
};

// Finds the node of the window and makes the tree of it. The type is read from the settings of the node, but not used.
// FUNCTION: KNIGHTRIDER 0x004a2850
void CDaviMenuStateCreateWindow::Unk0x004a2850(const CUnkTextInfo* p_info)
{
    LogByCall("CreateTree ()");
    CUnkWalkedNode* node = FindWindow(m_level->m_scene->m_root);
    CDaviIniFakeFile* file;
    {
        DaviString name = Unk0x0048dda0(node);
        DaviString text = Unk0x0048df10(node);
        file = new CDaviIniFakeFile(name, text);
    }
    DaviString type = reinterpret_cast<CDaviSettingList*>(file)
                          ->Unk0x004dc210("General")
                          ->Unk0x004dca10("Type", "")
                          ->Unk0x004dd850();
    DaviString name = reinterpret_cast<CDaviSettingList*>(file)
                          ->Unk0x004dc210("General")
                          ->Unk0x004dca10("Name", "")
                          ->Unk0x004dd850();
    CDaviMenuControlTreeNode* window =
        new CDaviMenuControlTreeNode(0, node, reinterpret_cast<int>(file), reinterpret_cast<int>(m_type), name);
    DeleteTree();
    m_tree.Add(window);
    Unk0x004a2ae0(window, node, p_info);
    m_count = m_tree.Count();
    m_next = 0;
}

// Goes through the groups below a node. For one with the type of a menu control it adds an item to the tree, which owns
// the file from then on, and puts what is below the group under that item. For another type it makes the object at once.
// When there is no such type it makes nothing. In these two cases it deletes the file, and what is below the group comes
// under p_parent.
// FUNCTION: KNIGHTRIDER 0x004a2ae0
void CDaviMenuStateCreateWindow::Unk0x004a2ae0(
    CDaviMenuControlTreeNode* p_parent, CUnkWalkedNode* p_node, const CUnkTextInfo* p_info)
{
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkWalkedNode* child = p_node->m_children[i];
        if (child && child->IsKindOf(&g_unk0x0065cdb0)) {
            CUnkWalkedNode* node = Cast(&g_unk0x0065cdb0, child);
            CDaviIniFakeFile* file;
            {
                DaviString name = Unk0x0048dda0(node);
                DaviString text = Unk0x0048df10(node);
                file = new CDaviIniFakeFile(name, text);
            }
            DaviString typeName = reinterpret_cast<CDaviSettingList*>(file)
                                      ->Unk0x004dc210("General")
                                      ->Unk0x004dca10("Type", "None")
                                      ->Unk0x004dd850();
            CDaviGameObjectType* type = static_cast<CDaviGameObjectType*>(
                reinterpret_cast<CUnk0x004b5270*>(m_level.Get())->Unk0x004b5270(typeName));
            CDaviMenuControlType* controlType = dynamic_cast<CDaviMenuControlType*>(type);
            if (controlType) {
                DaviString name = reinterpret_cast<CDaviSettingList*>(file)
                                      ->Unk0x004dc210("General")
                                      ->Unk0x004dca10("Name", "")
                                      ->Unk0x004dd850();
                CDaviMenuControlTreeNode* control = new CDaviMenuControlTreeNode(reinterpret_cast<int>(p_parent), node,
                    reinterpret_cast<int>(file), reinterpret_cast<int>(controlType), name);
                m_tree.Add(control);
                Unk0x004a2ae0(control, node, p_info);
            }
            else if (type) {
                CUnkMakeObject make = reinterpret_cast<CUnkMakeObject>(&CUnkStateMaker::Unk0x004bded0);
                // The variable was found by searching: it gives the registers of the original.
                int makeInfo = p_info->m_unk0x08;
                void* object = (reinterpret_cast<CUnkStateMaker*>(type)->*make)(reinterpret_cast<NiNode*>(node),
                    reinterpret_cast<int>(file), reinterpret_cast<int>(m_level.Get()), makeInfo);
                if (object) {
                    reinterpret_cast<CUnkLevelObjects*>(m_level.Get())->Unk0x004b5560(object);
                }
                delete file;
                Unk0x004a2ae0(p_parent, node, p_info);
            }
            else {
                delete file;
                Unk0x004a2ae0(p_parent, node, p_info);
            }
        }
    }
}

// One step of the state: first the tree, then ten controls each time. When there is none left, 0x004a2d80 ends it: it
// calls vtable+0x48 of the parts of the window and of the window, and sets m_done.
// A quirk of the original: the loop does not look at m_done, so in the last step 0x004a2d80 does that end again for each
// turn that is left, up to ten times in all. The number in the line counts down to 1 and then stays 1.
// That case 0 is written apart from case 1 was found by searching: the compiler puts the two together, but keeps the
// table.
// FUNCTION: KNIGHTRIDER 0x004a3080
void CDaviMenuStateCreateWindow::Unk0x004a3080(const CUnkTextInfo* p_info)
{
    switch (m_step) {
    case 2:
        Unk0x004a2850(p_info);
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, CDaviRCPtr<CUnkHeld>());
        break;
    case 3: {
        for (int i = 0; i < 10; i++) {
            reinterpret_cast<CUnkStepThrough*>(this)->Unk0x004a2d80(p_info);
            Log(DaviString::Format("Processing element %d", m_count - m_next + 1));
        }
        break;
    }
    case 4:
        m_done = true;
        break;
    case 0:
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, CDaviRCPtr<CUnkHeld>());
        break;
    case 1:
    default:
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, CDaviRCPtr<CUnkHeld>());
        break;
    }
}

// The whole work at once: the tree, all controls and what 0x004a2d80 does at the end, after which the tree goes. It does
// not set m_done.
// FUNCTION: KNIGHTRIDER 0x004a31d0
void CDaviMenuStateCreateWindow::Unk0x004a31d0(const CUnkTextInfo* p_info)
{
    Unk0x004a2850(p_info);
    for (int i = 0; i < m_tree.Count(); i++) {
        (*reinterpret_cast<CUnkTextPart**>(reinterpret_cast<CLeaf0x004a6a80*>(&m_tree)->Unk0x004a6a80(i)))
            ->Unk0x004a2680(p_info, reinterpret_cast<const CDaviRCPtr<CDaviRC>&>(m_level));
    }
    CUnkStepShape* shape = m_tree[0]->m_control;
    CUnkStepGroup* window = static_cast<CUnkStepGroup*>(
        shape ? (shape->IsKindOf(reinterpret_cast<const CUnkStepRtti*>(&g_unk0x0065aa18)) ? shape : 0) : 0);
    m_window = window;
    for (int j = 0; j < window->m_count; j++) {
        CUnkStepShape* part = window->m_parts[j]->m_shape;
        if (part) {
            part->Unk0x48();
        }
    }
    window->Unk0x48();
    DeleteTree();
}
