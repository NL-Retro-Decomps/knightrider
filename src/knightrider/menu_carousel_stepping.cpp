// The commands for the two carousels with pictures and with texts, and the texts of the second. The names beginning
// with CDaviMenu are the game's (from its RTTI); members, functions and the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "int_property.h"
#include "menu_animation_manager.h"
#include "menu_edit_controls.h"

// Refers to the animation with a name: 0x004911d0, at +0x10 of its table (0x00610ff4), looks that name up.
class CDaviMenuAnimationNameRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_name(p_name)
    {
    }
    virtual ~CDaviMenuAnimationNameRef();

    DaviString m_name; // 0x10
};

// Refers to an animation through a control: 0x004a1830, at +0x10 of its table (0x00611048), looks up a name that the
// control gives.
class CDaviMenuAnimationControlRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationControlRef(CDaviMenuControl* p_control)
        : CDaviMenuAnimationRef(true, true, false), m_control(p_control)
    {
    }
    virtual ~CDaviMenuAnimationControlRef();

    CDaviMenuControl* m_control; // 0x10
};

class CDaviGameState;
class CFixedProperty;

// The linker kept these for all counting pointers: the copying of one (game_state_tree.cpp), the release of the other
// (ini_file_system.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviMenuAnimationManager* operator->() const { return m_object; }

    CDaviMenuAnimationManager* m_object; // 0x00
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    CDaviMenuAnimationManager* operator->() const { return m_object; }

    CDaviMenuAnimationManager* m_object; // 0x00
};

// A copy whose release is a call.
class CUnkHeldAnimations : public CDaviRCPtr<CFixedProperty> {
public:
    __forceinline CUnkHeldAnimations(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(p_other);
    }
};

// What the two carousels have in common here. This class is ours: in the RTTI, CDaviMenuControlInteractive is directly
// above both.
class CUnkAnimatedControl : public CDaviMenuControlInteractive {
public:
    // The animations of the control. The original makes a counting pointer for each use. Its release is put in place,
    // except once in 0x00495a50, where it is a call. That these are functions that return the pointer was found by
    // trying.
    CDaviRCPtr<CDaviGameState> Animations() const { return KeptAnimations(); }
    CUnkHeldAnimations AnimationsReleasedByCall() const { return KeptAnimations(); }

    // The cast is only for the copying, which the linker kept under the other name.
    const CDaviRCPtr<CDaviGameState>& KeptAnimations() const
    {
        return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(m_animations);
    }

    char m_unk0x24c[0x3cc - 0x24c];
};

// For the properties, the comments give the names that the constructors give them: 0x00493dc0 in
// widget_control_constructors.cpp for this class, 0x00494900 in widget_text_carousel_constructor.cpp for the other.
class CDaviMenuControlCarouselSimple : public CUnkAnimatedControl {
public:
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    void Choose(int p_place)
    {
        if (p_place >= 0 && p_place < m_count.m_shown) {
            m_current.Unk0x004a6ff0(p_place);
        }
    }

    CDaviRCPtr<CDaviMenuAnimationManager> m_ownAnimations; // 0x3cc: a second manager, not used here
    char m_unk0x3d0[0x408 - 0x3d0];
    CUnkIntProperty m_current; // 0x408: "CurrentItem"
    char m_unk0x440[0x478 - 0x440];
    CUnkIntProperty m_count;          // 0x478: "ItemCount"
    CUnkByteProperty<bool> m_looping; // 0x4b0: "Looping"
};

// The maker of the text's picture (menu_text_generator_constructor.cpp).
class CDaviMenuTextGenerator {
public:
    char m_unk0x00[0x98];
};

// The class that object_factory_methods.cpp defines this method of the generator in.
class CUnkTextNode {
public:
    void Unk0x004a3f20(CDaviGameState* p_node); // object_factory_methods.cpp
};

// This is CDaviMenuControlCarouselText too: 0x004956d0 reads its 0x498, 0x940 and 0x94c. text_style_apply.cpp defines
// the function in a class with this name, so the call needs a cast.
class CUnkTextForm {
public:
    void Unk0x004956d0(); // text_style_apply.cpp: shows the chosen text
};

// The engine's node, as far as it is counted.
class NiNode {
public:
    virtual ~NiNode();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct IniEntry;

// Only what is used here. All of it is in ini_file.h, which cannot be included: the row of files in
// menu_animation_manager.h has to stay a declaration.
struct IniSection {
    int GetInt(const char* p_key, int p_default) const;
    DaviString ReadString(const char* p_key, const char* p_default) const;
};

// A row whose growing is put in place where it is used.
template <class T>
class CUnkGrowingRow : public DaviArray<T> {
public:
    void Append(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }
};

// A copy of the pointer to the node with the text. The linker kept one copy constructor for all such pointers.
class CUnkHeldNode {
public:
    __forceinline CUnkHeldNode(const CUnkHeldNode& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkHeldNode()
    {
        if (m_node) {
            m_node->Release();
        }
    }

    NiNode* m_node; // 0x00
};

class CDaviMenuControlCarouselText : public CUnkAnimatedControl {
public:
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    void Unk0x004954f0(IniSection* p_section);

    void ShowText() { reinterpret_cast<CUnkTextForm*>(this)->Unk0x004956d0(); }
    void Choose(int p_place)
    {
        if (p_place >= 0 && p_place < m_count.m_shown) {
            m_current.Unk0x004a6ff0(p_place);
            ShowText();
        }
    }

    CDaviMenuTextGenerator m_generator; // 0x3cc
    CUnkIntProperty m_current;          // 0x464: "CurrentItem"
    CUnkIntProperty m_count;            // 0x49c: "ItemCount"
    CUnkByteProperty<bool> m_looping;   // 0x4d4: "Looping"
    char m_unk0x504[0x8dc - 0x504];
    CUnkHeldNode m_textNode; // 0x8dc: the value of "TextNode"
    char m_unk0x8e0[0x940 - 0x8e0];
    CUnkGrowingRow<DaviString> m_texts;   // 0x940
    CUnkGrowingRow<IniEntry*> m_textIds;  // 0x94c: numbers; the linker kept the functions of this row
};

// Goes to the previous or the next place, and adds references to the animation "ClickLeft" or "ClickRight" and to that
// of the control, LIKELY to play them: the names are the only basis. Without looping, the first and the last place are
// the ends; the references are added there too. In OnCommandHere the cases 1001 and 1002 never run, because the switch
// here takes them; the original has that dead code too.
// FUNCTION: KNIGHTRIDER 0x00494500
bool CDaviMenuControlCarouselSimple::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    int place = m_current.m_shown;
    switch (p_command->m_info->m_id) {
    case 1001:
        place--;
        if (place < 0) {
            if (m_looping.Value()) {
                place += m_count.m_shown;
            }
            else {
                place = 0;
            }
        }
        Choose(place);
        Animations()->AddHere(new CDaviMenuAnimationNameRef("ClickLeft", false, false, true));
        Animations()->AddHere(new CDaviMenuAnimationControlRef(this));
        return true;
    case 1002:
        place++;
        if (place >= m_count.m_shown) {
            if (m_looping.Value()) {
                place = 0;
            }
            else {
                place = m_count.m_shown - 1;
            }
        }
        Choose(place);
        Animations()->AddHere(new CDaviMenuAnimationNameRef("ClickRight", false, false, true));
        Animations()->Add(new CDaviMenuAnimationControlRef(this));
        return true;
    default:
        return OnCommandHere(p_command, p_arg);
    }
}

// Goes to the previous or the next place, and adds references to the animation "ClickLeft" or "ClickRight" and to that
// of the control, LIKELY to play them: the names are the only basis. Without looping, the first and the last place are
// the ends; the references are added there too. In OnCommandHere the cases 1001 and 1002 never run, because the switch
// here takes them; the original has that dead code too.
// FUNCTION: KNIGHTRIDER 0x00495a50
bool CDaviMenuControlCarouselText::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    int place = m_current.m_shown;
    switch (p_command->m_info->m_id) {
    case 1001:
        place--;
        if (place < 0) {
            if (m_looping.Value()) {
                place += m_count.m_shown;
            }
            else {
                place = 0;
            }
        }
        Choose(place);
        Animations()->AddHere(new CDaviMenuAnimationNameRef("ClickLeft", false, false, true));
        Animations()->AddHere(new CDaviMenuAnimationControlRef(this));
        return true;
    case 1002:
        place++;
        if (place >= m_count.m_shown) {
            if (m_looping.Value()) {
                place = 0;
            }
            else {
                place = m_count.m_shown - 1;
            }
        }
        Choose(place);
        Animations()->AddHere(new CDaviMenuAnimationNameRef("ClickRight", false, false, true));
        AnimationsReleasedByCall()->Add(new CDaviMenuAnimationControlRef(this));
        return true;
    default:
        return OnCommandHere(p_command, p_arg);
    }
}

// The depth was found by trying: with it the old texts are destroyed by a call of their deleting destructor
// (0x0043c2d0). It has to hold until the end of the file, so this function stays the last one.
#pragma inline_depth(2)
// Reads the texts to choose from and the number of each, hands the node of "TextNode" to the generator, and shows the
// chosen text. The cast of the node is only for the parameter type that the definition of 0x004a3f20 has.
// FUNCTION: KNIGHTRIDER 0x004954f0
void CDaviMenuControlCarouselText::Unk0x004954f0(IniSection* p_section)
{
    m_texts.Clear(true);
    m_textIds.Clear(true);
    for (int i = 0; i < m_count.m_shown; i++) {
        DaviString text(p_section->ReadString(DaviString::Format("Text%d", i).Text(), ""));
        int id = p_section->GetInt(DaviString::Format("TextID%d", i).Text(), -1);
        m_texts.Append(text);
        m_textIds.Append(reinterpret_cast<IniEntry* const&>(id));
    }
    reinterpret_cast<CUnkTextNode*>(&m_generator)
        ->Unk0x004a3f20(reinterpret_cast<CDaviGameState*>(CUnkHeldNode(m_textNode).m_node));
    ShowText();
}
