// The start of the game state of the simulation: a debug menu in which a mission is ended with a result and a score of
// choice. CAppGameStateSimGame, CDebugMenuState, CDebugMenuItem, CDebugItemDone, CDebugMenuItemToggleList, CGameResultPair,
// CGameScorePair, CDaviObjectWithRefProp and CDaviObjectRefProp are the game's names (from its RTTI), CDaviObjectPtr is
// too (from its templates), the other names are ours. The end of this state is in sim_game_state_end.cpp, which
// describes the members with the types that its destructor needs.

#define DAVI_RC_CALLS_DELETE_THIS
#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "debug_menu.h"

class CUnkHeld : public CDaviRC {};

// A font (debug_menu_making.cpp).
class CUnkMenuFont : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

class CDaviNiFontMgr : public CDaviRC {};

class CDaviObjectRefProp;

class CDaviObjectWithRefProp : public CDaviObjectVirtual {
public:
    CDaviObjectWithRefProp();
    virtual ~CDaviObjectWithRefProp();

    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp

    CDaviRCPtr<CDaviRC> m_prop; // 0x04
};

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: points a counted pointer at an object
};

// The original copies and releases its counted pointers in several ways: it calls the destructor or Release, or it has
// them in place. The compiler chose that by the room it had left; here it is written out.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340, game_state_tree.cpp

    CDaviGameState* m_object;
};

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940, ini_file_system.cpp

    CFixedProperty* m_object;
};

__forceinline void CopyPointer(void* p_to, const void* p_from)
{
    static_cast<CDaviRCPtr<CDaviGameState>*>(p_to)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
        *static_cast<const CDaviRCPtr<CDaviGameState>*>(p_from));
}

// An object that is released in place.
class CUnkInPlaceItem : public CDaviRC {
public:
    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

struct CUnkPointerInPlace {
    __forceinline CUnkPointerInPlace(const void* p_other) { CopyPointer(this, p_other); }
    __forceinline ~CUnkPointerInPlace()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CUnkInPlaceItem* m_object;
};

struct CUnkPointerByRelease {
    __forceinline CUnkPointerByRelease(const void* p_other) { CopyPointer(this, p_other); }
    __forceinline ~CUnkPointerByRelease()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }

    void* m_object;
};

struct CUnkPointerByCall {
    CUnkPointerByCall() { m_pointer.m_object = 0; }
    __forceinline CUnkPointerByCall(const void* p_other) { CopyPointer(this, p_other); }
    __forceinline CUnkPointerByCall(CDebugMenuItem* p_item)
    {
        m_pointer.m_object = reinterpret_cast<CFixedProperty*>(p_item);
        if (p_item) {
            p_item->AddRef();
        }
    }

    CDaviRCPtr<CFixedProperty> m_pointer;
};

__forceinline void SetPointer(void* p_pointer, void* p_object)
{
    static_cast<CUnk0x004c5b50*>(p_pointer)->Unk0x004c5b50(static_cast<CUnkMarked*>(p_object));
}

__forceinline void SetInPlace(CDaviRCPtr<CDebugMenuItem>& p_pointer, CDebugMenuItem* p_item)
{
    if (p_item) {
        p_item->AddRef();
    }
    if (p_pointer.Get()) {
        reinterpret_cast<CUnkInPlaceItem*>(p_pointer.Get())->Drop();
    }
    *reinterpret_cast<CDebugMenuItem**>(&p_pointer) = p_item;
}

// A pointer to an object through its reference.
class CDaviGameObject;

template <class T>
class CDaviObjectPtr;

template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    CDaviObjectPtr() : m_prop(0) {}
    ~CDaviObjectPtr(); // 0x0043b680, menu_window_focus.cpp

    void* m_prop; // 0x00
};

// P is the way in which the pointer to the reference is released.
template <class P>
__forceinline void PointAt(CDaviObjectPtr<CDaviGameObject>& p_pointer, CDaviObjectWithRefProp* p_object, P*)
{
    if (!p_object) {
        SetPointer(&p_pointer, 0);
    }
    else {
        typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*GetRef)();
        P prop(&(p_object->*reinterpret_cast<GetRef>(&CDaviObjectWithRefProp::Unk0x004da710))());
        SetPointer(&p_pointer, *reinterpret_cast<void**>(&prop));
    }
}

class CUnkTarget0x0043b770;

template <>
class CDaviObjectPtr<CUnkTarget0x0043b770> {
public:
    CDaviObjectPtr<CUnkTarget0x0043b770>& operator=(CUnkTarget0x0043b770* p_object); // object_ptr_setters.cpp
};

// A name and a result: what the menu puts behind it (counted_constructors_two.cpp).
class CGameResultPair : public CDaviObjectWithRefProp {
public:
    CGameResultPair(DaviString p_name, int p_value);

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

class CGameScorePair : public CDaviObjectWithRefProp {
public:
    CGameScorePair(DaviString p_name, int p_value);
    virtual ~CGameScorePair();

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

// The line that ends the menu.
// VTABLE: KNIGHTRIDER 0x0060e94c
class CDebugItemDone : public CDebugMenuItem {
public:
    CDebugItemDone(const DaviString& p_text) : CDebugMenuItem(p_text) {}
};

class CDebugMenuItemToggleList : public CDebugMenuItem {
public:
    CDebugMenuItemToggleList(const DaviString& p_label, const DaviArray<DaviString>& p_names,
                             int p_current); // constructors_with_steps.cpp

    char m_unk0x98[0xac - 0x98];
};

class CUnkOwnedPanel;

class CUnkPanelList {
public:
    void Unk0x00420a50(const CDaviRCPtr<CUnkOwnedPanel>& p_item, int p_font); // list_adds_and_named_lines.cpp
};

class CUnkMissionData;

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: where the name is
};

class CUnkMissionKeeper {
public:
    CUnkMissionData* Unk0x00417750(int p_id); // form_button_texts.cpp
};

class CUnkMissionData {
public:
    char m_unk0x00[0x3c];
    CUnk0x0043fcc0* m_info; // 0x3c
};

struct CUnkMissionState {
    char m_unk0x00[0x08];
    CUnkMissionKeeper m_keeper; // 0x08
    char m_unk0x09[0x8c - 0x09];
    int m_mission; // 0x8c
};

class CApplication {
public:
    char m_unk0x00[0x3ac];
    CUnkMissionState* m_missions; // 0x3ac
};

struct CArg8_3ac;

class CLeaf0x00417bb0 {
public:
    void Unk0x00417bb0(CArg8_3ac* p_info); // leaf_getters_100.cpp
};

class CUnkNameLists {
public:
    void Unk0x00417be0(int p_unused); // debug_list_names.cpp
};

extern unsigned char g_unk0x00659438; // leaf_getters_50.cpp: that the menu is done

// The pointer in the rows; the linker folded the functions of its row with those of others.
struct CUnkAttachedPtr {
    __forceinline CUnkAttachedPtr(const CUnkAttachedPtr& p_other) { CopyPointer(this, &p_other); }
    ~CUnkAttachedPtr();

    void* m_object;
};

struct IniSection;

template <>
int DaviArray<IniSection*>::NextCapacity(int p_needed) const; // ini_file.cpp

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray();

    void Add(const CUnkAttachedPtr& p_item); // 0x004b38b0, row_growth_and_walks.cpp
    void Reserve(int p_capacity);            // 0x0043c220, the same

    // The same as Add, in place.
    __forceinline void AddInPlace(const CUnkAttachedPtr& p_item)
    {
        MakeRoom(1);
        new (m_items + m_count) CUnkAttachedPtr(p_item);
        m_count++;
    }
    __forceinline void MakeRoom(int p_count)
    {
        if (m_count + p_count > m_capacity) {
            Reserve(reinterpret_cast<const DaviArray<IniSection*>*>(this)->NextCapacity(m_count + p_count));
        }
    }

    CUnkAttachedPtr* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

template <>
__forceinline int DaviArray<DaviString>::NextCapacity(int p_needed) const
{
    return reinterpret_cast<const DaviArray<IniSection*>*>(this)->NextCapacity(p_needed);
}

template <>
void DaviArray<DaviString>::Reserve(int p_capacity); // ini_file.cpp

class CUnkStringList {
public:
    void Unk0x0043b160(const DaviString& p_item); // string_list_appends.cpp: the same as a call
};

class CLeaf0x004177c0 {
public:
    CDaviRCPtr<CDaviRC> Unk0x004177c0() const; // leaf_getters_100b.cpp: the first page
};

class CLeaf0x004177e0 {
public:
    CDaviRCPtr<CDaviRC> Unk0x004177e0() const; // leaf_getters_100b.cpp: the font
};

class CAppGameStateSimGame : public CDebugMenuState {
public:
    CAppGameStateSimGame(CUnkStepInfo* p_info);
    virtual ~CAppGameStateSimGame(); // sim_game_state_end.cpp

    CDaviRCPtr<CDebugMenuItem> m_resultItem; // 0x11c
    int m_result;                            // 0x120
    DaviArray<CUnkAttachedPtr> m_results;    // 0x124
    DaviArray<DaviString> m_resultNames;     // 0x130
    CDaviRCPtr<CDebugMenuItem> m_scoreItem;  // 0x13c
    int m_score;                             // 0x140
    DaviArray<CUnkAttachedPtr> m_scores;     // 0x144
    DaviArray<DaviString> m_scoreNames;      // 0x150
};

// The first page and the font, with the ways in which the copies of their pointers are released.
template <class P>
__forceinline CUnkPanelList* List(const P& p_root)
{
    return *reinterpret_cast<CUnkPanelList* const*>(&p_root);
}

template <class P>
__forceinline int Font(const P& p_font)
{
    return reinterpret_cast<int>(&p_font);
}

typedef CUnkPointerByRelease (CLeaf0x004177c0::*CUnkRootByRelease)() const;
typedef CUnkPointerByCall (CLeaf0x004177c0::*CUnkRootByCall)() const;
typedef CUnkPointerByCall (CLeaf0x004177e0::*CUnkFontByCall)() const;

template <class P>
__forceinline const CDaviRCPtr<CUnkOwnedPanel>& Item(const P& p_item)
{
    return reinterpret_cast<const CDaviRCPtr<CUnkOwnedPanel>&>(p_item);
}

// Does not match yet: from 0x004176a0 on the scratch registers are one further in the original.
// FUNCTION: KNIGHTRIDER 0x00416ba0
CAppGameStateSimGame::CAppGameStateSimGame(CUnkStepInfo* p_info)
    : CDebugMenuState("Game Simulation", p_info), m_result(1)
{
    CApplication* application = p_info->m_application;
    DaviString name;
    DaviString label;
    CUnkPointerByCall item;
    g_unk0x00659438 = 0;
    reinterpret_cast<CLeaf0x00417bb0*>(this)->Unk0x00417bb0(reinterpret_cast<CArg8_3ac*>(p_info));

    CUnkPointerByCall done(new CDebugItemDone("< DONE >"));
    List(CUnkPointerInPlace(&m_root))->Unk0x00420a50(Item(done), Font(CUnkPointerInPlace(&m_font)));

    CDaviObjectPtr<CDaviGameObject> result;
    label = "Completed";
    PointAt(result, new CGameResultPair(label, 0), static_cast<CUnkPointerByRelease*>(0));
    m_results.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(result));
    m_resultNames.Add(label);
    label = "Failed";
    PointAt(result, new CGameResultPair(label, 1), static_cast<CUnkPointerByRelease*>(0));
    m_resultNames.Add(label);
    m_results.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(result));
    label = "Aborted";
    PointAt(result, new CGameResultPair(label, 2), static_cast<CUnkPointerByRelease*>(0));
    m_resultNames.Add(label);
    m_results.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(result));
    SetInPlace(m_resultItem, new CDebugMenuItemToggleList("Completed:", m_resultNames, 0));
    List(CUnkPointerByRelease(&m_root))->Unk0x00420a50(Item(m_resultItem), Font(CUnkPointerByRelease(&m_font)));

    CDaviObjectPtr<CDaviGameObject> score;
    label = "100";
    PointAt(score, new CGameScorePair(label, 0), static_cast<CUnkPointerByCall*>(0));
    m_scores.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(score));
    m_scoreNames.Add(label);
    label = "150";
    PointAt(score, new CGameScorePair(label, 1), static_cast<CUnkPointerByCall*>(0));
    m_scores.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(score));
    m_scoreNames.Add(label);
    label = "200";
    PointAt(score, new CGameScorePair(label, 2), static_cast<CUnkPointerByCall*>(0));
    m_scores.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(score));
    m_scoreNames.Add(label);
    label = "250";
    PointAt(score, new CGameScorePair(label, 3), static_cast<CUnkPointerByCall*>(0));
    m_scores.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(score));
    m_scoreNames.Add(label);
    label = "300";
    PointAt(score, new CGameScorePair(label, 4), static_cast<CUnkPointerByCall*>(0));
    m_scores.AddInPlace(reinterpret_cast<CUnkAttachedPtr&>(score));
    reinterpret_cast<CUnkStringList&>(m_scoreNames).Unk0x0043b160(label);
    label = "500";
    reinterpret_cast<CDaviObjectPtr<CUnkTarget0x0043b770>&>(score) =
        reinterpret_cast<CUnkTarget0x0043b770*>(new CGameScorePair(label, 5));
    m_scores.Add(reinterpret_cast<CUnkAttachedPtr&>(score));
    reinterpret_cast<CUnkStringList&>(m_scoreNames).Unk0x0043b160(label);
    SetPointer(&m_scoreItem, new CDebugMenuItemToggleList("Score:", m_scoreNames, 0));
    List((reinterpret_cast<CLeaf0x004177c0*>(this)->*reinterpret_cast<CUnkRootByRelease>(&CLeaf0x004177c0::Unk0x004177c0))())
        ->Unk0x00420a50(Item(m_scoreItem), Font((reinterpret_cast<CLeaf0x004177e0*>(this)->*reinterpret_cast<CUnkFontByCall>(&CLeaf0x004177e0::Unk0x004177e0))()));

    CUnkMissionState* missions = application->m_missions;
    name = *static_cast<const DaviString*>(
        missions->m_keeper.Unk0x00417750(missions->m_mission)->m_info->Unk0x0043fcc0());
    SetPointer(&item, new CDebugMenuItem(name));
    List((reinterpret_cast<CLeaf0x004177c0*>(this)->*reinterpret_cast<CUnkRootByCall>(&CLeaf0x004177c0::Unk0x004177c0))())
        ->Unk0x00420a50(Item(item), Font((reinterpret_cast<CLeaf0x004177e0*>(this)->*reinterpret_cast<CUnkFontByCall>(&CLeaf0x004177e0::Unk0x004177e0))()));
    reinterpret_cast<CUnkNameLists*>(this)->Unk0x00417be0(reinterpret_cast<int>(p_info));
}
