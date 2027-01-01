// Keys, commands and typed characters in the control with a grid of characters. The names beginning with CDaviMenu are
// the game's (from its RTTI); members, functions and the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "menu_animation_manager.h"
#include "menu_edit_controls.h"

class CDaviMenuAnimationNameRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationNameRef(
        const DaviString& p_name, bool p_unk0, bool p_unk1, bool p_unk2); // counted_constructors_two.cpp

    DaviString m_name; // 0x10
};

class CDaviMenuAnimationEditGridRef : public CDaviMenuAnimationNameRef {
public:
    CDaviMenuAnimationEditGridRef(void* p_grid, const DaviString& p_name, bool p_unk0, bool p_unk1,
        bool p_unk2); // counted_constructors_two.cpp
    // The same, put in place where the original does so; the last argument is not used.
    CDaviMenuAnimationEditGridRef(
        void* p_grid, const DaviString& p_name, bool p_unk0, bool p_unk1, bool p_unk2, int)
        : CDaviMenuAnimationNameRef(p_name, p_unk0, p_unk1, p_unk2), m_grid(p_grid)
    {
    }
    virtual ~CDaviMenuAnimationEditGridRef();

    void* m_grid;  // 0x14
    int m_unk0x18; // 0x18
};

// Statics of another class, named where they are defined (static_members_497820.cpp).
struct CUnkStatics0x00497820 {
    static DaviString s_unk0x0065aa48; // "Select"
    static DaviString s_unk0x0065aaa8; // "Deselect"
    static DaviString s_unk0x0065aa0c; // "Selected"
};

class NiNode;

class CDaviMenuControlEditGridCell : public CDaviMenuObject {
public:
    void Unk0x00497b70(int p_unk);      // widget_z_edit_grid_cell.cpp: selects the cell
    void Unk0x00497cd0(int p_unk);      // widget_z_edit_grid_cell.cpp: ends that
    void Unk0x00497de0(NiNode* p_node); // menu_edit_grid_cells.cpp: shows the character

    void SetCharacter(char p_character)
    {
        if (m_character != p_character) {
            m_character = p_character;
            Unk0x00497de0(m_picture);
        }
    }

    CDaviMenuAnimationManager* m_animations; // 0x08
    NiNode* m_picture;                       // 0x0c
    char m_unk0x10[0x18 - 0x10];
    char m_character; // 0x18
    bool m_selected;  // 0x19: m_unk0x19 in the other files with this class
};

class CUnkControl4992c0 {
public:
    int Unk0x004992c0(char p_char); // name_and_character_searches.cpp
};

class CDaviGameState;
class CFixedProperty;

// The linker kept these for all counting pointers: the copying of one (game_state_tree.cpp), the release of the other
// (ini_file_system.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CUnkMethodCall* m_object; // 0x00
};

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();

    CUnkMethodCall* m_object; // 0x00
};

class CUnkHeldCall : public CDaviRCPtr<CFixedProperty> {
public:
    __forceinline CUnkHeldCall(const CDaviRCPtr<CUnkMethodCall>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
};

// The work of 0x0049dcc0, put in place.
static inline void CallAll(CUnkValueListeners* p_listeners, CDaviMenuControl* p_control)
{
    for (int i = 0; i < p_listeners->m_count; i++) {
        CUnkHeldCall call(p_listeners->m_items[i]);
        if (call.m_object) {
            call.m_object->Unk0x0049dca0(reinterpret_cast<int>(p_control));
        }
    }
}

// Something that may take a command or a character before the control does.
class CUnkEditGridHandler {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual bool Handle(CDaviMenuControl* p_control); // vtable+0x08

    int m_unk0x04;
    char m_character; // 0x08
    int m_id;         // 0x0c: the number of the command
};

// For the properties, the comments give the names that the constructor at 0x00497f10 gives them.
class CDaviMenuControlEditGrid : public CDaviMenuControlInteractive {
public:
    virtual bool OnKey(CUnkKeyboard* p_keyboard, CUnkMenuCommand* p_command, int p_shift);
    virtual bool OnCommand(CUnkMenuCommand* p_command, int p_arg);

    void Unk0x00498410(); // menu_edit_grid_cells.cpp: collects the nodes of the text
    void Unk0x004985d0(); // menu_edit_grid_cells.cpp: collects the nodes of the grid
    void Unk0x004987d0();
    void Unk0x00498ec0(char p_character);
    void Unk0x00499340(char p_character); // form_button_texts.cpp: makes the cell of a character the current one

    // The characters to choose from: the function at 0x004992a0, and the same put in place.
    char Item(int p_index) const { return reinterpret_cast<const CUnkNames428*>(this)->Unk0x004992a0(2).At(p_index); }
    DaviString ItemsHere() const { return m_items.Unk0x004a7c90(2); }
    int IndexOf(char p_character) { return reinterpret_cast<CUnkControl4992c0*>(this)->Unk0x004992c0(p_character); }

    __forceinline int IndexOfHere(char p_character) const
    {
        DaviString items(m_shownItems);
        for (unsigned int i = 0; i < items.Length(); i++) {
            if (toupper(p_character) == toupper(items.At(i))) {
                return i;
            }
        }
        return -1;
    }
    __forceinline int IndexOfThrough(char p_character) const
    {
        DaviString items(reinterpret_cast<const CUnkNames428*>(this)->Unk0x004992a0(2));
        for (unsigned int i = 0; i < items.Length(); i++) {
            if (toupper(p_character) == toupper(items.At(i))) {
                return i;
            }
        }
        return -1;
    }

    // Lets the handlers take a character. True when one did.
    bool IsHandled(char p_character)
    {
        bool handled = false;
        for (int i = 0; i < m_handlers.Count(); i++) {
            if (toupper(m_handlers.At(i)->m_character) == toupper(p_character) && m_handlers.At(i)->Handle(this)) {
                handled = true;
            }
        }
        return handled;
    }

    __forceinline CDaviMenuControlEditGridCell* CellAt(int p_column, int p_row) const
    {
        return m_cells.At(p_row * m_columns.Value() + p_column);
    }
    CDaviMenuControlEditGridCell* Cell() const { return CellAt(m_column, m_row); }

    void MoveToColumn(int p_column)
    {
        if (p_column >= 0 && p_column < m_columns.Value() && p_column != m_column) {
            Cell()->Unk0x00497cd0(reinterpret_cast<int>(this));
            m_column = p_column;
            Cell()->Unk0x00497b70(reinterpret_cast<int>(this));
            m_moveListeners.Unk0x0049dcc0(reinterpret_cast<int>(this));
        }
    }
    void MoveToRow(int p_row)
    {
        if (p_row >= 0 && p_row < m_rows.Value() && p_row != m_row) {
            Cell()->Unk0x00497cd0(reinterpret_cast<int>(this));
            m_row = p_row;
            Cell()->Unk0x00497b70(reinterpret_cast<int>(this));
            m_moveListeners.Unk0x0049dcc0(reinterpret_cast<int>(this));
        }
    }

    char m_unk0x24c[0x3cc - 0x24c];
    CUnkByteProperty<char> m_backSpace; // 0x3cc: "BackSpace"
    CUnkNames2c m_items;                // 0x3fc: "Characters", the characters to choose from
    char m_unk0x3fd[0x430 - 0x3fd];
    DaviString m_shownItems;        // 0x430: their value, the third text of the property
    CUnkNumberValue<int> m_columns; // 0x434: "ColCount"
    CUnkNumberValue<int> m_rows;    // 0x46c: "RowCount"
    int m_column;                   // 0x4a4
    int m_row;                      // 0x4a8
    // This row and the one at 0x4f8 hold counting pointers (menu_edit_grid_cells.cpp fills them). Here they are only
    // read, and plain pointers have the same layout.
    CUnkPointerRow<CDaviMenuControlEditGridCell> m_cells;      // 0x4ac
    CUnkNumberValue<int> m_length;                             // 0x4b8: "TextLength", the length of the longest text
    DaviString m_text;                                         // 0x4f0
    int m_caret;                                               // 0x4f4: the place of the next character
    CUnkPointerRow<CDaviMenuControlEditGridCell> m_characters; // 0x4f8: the characters of the text
    CUnkValueListeners m_moveListeners;                        // 0x504
    char m_typed;                                              // 0x510: the character that was typed last
    CUnkValueListeners m_typeListeners;                        // 0x514
    CUnkPointerRow<CUnkEditGridHandler> m_handlers;            // 0x520
};

// Collects the cells, gives them their characters and selects the current cell and the place in the text.
// FUNCTION: KNIGHTRIDER 0x004987d0
void CDaviMenuControlEditGrid::Unk0x004987d0()
{
    Unk0x00498410();
    Unk0x004985d0();
    int i;
    for (i = 0; i < m_characters.Count(); i++) {
        if (i < m_text.Length()) {
            m_characters.At(i)->SetCharacter(m_text.At(i));
        }
        else {
            m_characters.At(i)->SetCharacter(' ');
        }
    }
    for (i = 0; i < m_cells.Count(); i++) {
        if (i < ItemsHere().Length()) {
            m_cells.At(i)->SetCharacter(ItemsHere().At(i));
        }
        else {
            m_cells.At(i)->SetCharacter(' ');
        }
    }
    CDaviMenuControlEditGridCell* cell = Cell();
    if (!cell->m_selected) {
        cell->m_selected = true;
        cell->m_animations->Add(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa48, false, false, false, 0));
        cell->m_animations->Add(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa0c, true, true, false));
    }
    cell = m_characters.At(m_caret);
    if (!cell->m_selected) {
        cell->m_selected = true;
        cell->m_animations->AddHere(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa48, false, false, false, 0));
        cell->m_animations->AddHere(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa0c, true, true, false, 0));
    }
}

// Types the character of a key when it is one of the characters to choose from. Other keys go to the window, except
// the tab key, which moves the focus.
// FUNCTION: KNIGHTRIDER 0x00498a90
bool CDaviMenuControlEditGrid::OnKey(CUnkKeyboard* p_keyboard, CUnkMenuCommand* p_command, int p_shift)
{
    char character = p_keyboard->Unk0x004c8bc0(p_command->Key());
    if (p_command->Key() == c_keyBackSpace) {
        character = m_backSpace.Value();
    }
    if (IndexOfHere(character) != -1) {
        Unk0x00499340(character);
        Unk0x00498ec0(character);
        return true;
    }
    if (p_command->Key() != c_keyTab) {
        if (Window() && (void*) Window() != this) {
            return Window()->OnKey(p_keyboard, p_command, p_shift);
        }
        return false;
    }
    if (p_shift) {
        Window()->Unk0x004a6070();
        return true;
    }
    Window()->Unk0x004a5ed0();
    return true;
}

// Moves the current cell or types its character. The handlers go first: a command that one of them takes ends here.
// FUNCTION: KNIGHTRIDER 0x00498be0
bool CDaviMenuControlEditGrid::OnCommand(CUnkMenuCommand* p_command, int p_arg)
{
    bool handled = false;
    for (int i = 0; i < m_handlers.Count(); i++) {
        CUnkEditGridHandler* handler = m_handlers.At(i);
        if (handler->m_id == p_command->m_info->m_id && handler->Handle(this)) {
            handled = true;
        }
    }
    if (handled) {
        return true;
    }
    switch (p_command->m_info->m_id) {
    case 1005:
        Unk0x00498ec0(Cell()->m_character);
        return true;
    case 1001:
        MoveToColumn((m_columns.Value() + m_column - 1) % m_columns.Value());
        return true;
    case 1002:
        MoveToColumn((m_columns.Value() + m_column + 1) % m_columns.Value());
        return true;
    case 1003:
        MoveToRow((m_row + m_rows.Value() - 1) % m_rows.Value());
        return true;
    case 1004: {
        // MoveToRow, with the work of 0x00497cd0 put in place.
        int row = (m_row + m_rows.Value() + 1) % m_rows.Value();
        if (row >= 0 && row < m_rows.Value() && row != m_row) {
            CDaviMenuControlEditGridCell* cell = Cell();
            if (cell->m_selected) {
                cell->m_selected = false;
                cell->m_animations->Add(new CDaviMenuAnimationEditGridRef(
                    this, CUnkStatics0x00497820::s_unk0x0065aaa8, false, false, false));
            }
            m_row = row;
            Cell()->Unk0x00497b70(reinterpret_cast<int>(this));
            m_moveListeners.Unk0x0049dcc0(reinterpret_cast<int>(this));
        }
        break; // not a return, as above: this form was found by searching and decides where the code of the end goes
    }
    default:
        return OnCommandHere(p_command, p_arg);
    }
    return true;
}

// Adds a character to the text when it is not full, or takes the last one away for the back space character.
// FUNCTION: KNIGHTRIDER 0x00498ec0
void CDaviMenuControlEditGrid::Unk0x00498ec0(char p_character)
{
    if (IsHandled(p_character)) {
        return;
    }
    if (IndexOf(p_character) == -1) {
        return;
    }
    m_typed = Item(IndexOfThrough(p_character));
    CallAll(&m_typeListeners, this);
    // From here the same again, LIKELY because a listener may have changed the character. Only the test looks at the
    // character as it is now: the original looks p_character itself up.
    char typed = m_typed;
    if (IndexOf(typed) == -1) {
        return;
    }
    m_typed = Item(IndexOfThrough(p_character));
    DaviString& text = m_text;
    if (p_character == m_backSpace.Value()) {
        if (text.Length() <= 0) {
            return;
        }
        text.Remove(text.Length() - 1, 1);
    }
    else {
        if (text.Length() >= (unsigned int) m_length.Value()) {
            return;
        }
        text += p_character;
    }
    for (int k = 0; k < m_characters.Count(); k++) {
        if (k < text.Length()) {
            m_characters.At(k)->SetCharacter(text.At(k));
        }
        else {
            m_characters.At(k)->SetCharacter(' ');
        }
    }
    CDaviMenuControlEditGridCell* cell = m_characters.At(m_caret);
    if (cell->m_selected) {
        cell->m_selected = false;
        cell->m_animations->AddHere(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aaa8, false, false, false));
    }
    m_caret = text.Length();
    if (m_caret >= m_characters.Count()) {
        m_caret = m_characters.Count() - 1;
    }
    cell = m_characters.At(m_caret);
    if (!cell->m_selected) {
        cell->m_selected = true;
        cell->m_animations->AddHere(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa48, false, false, false, 0));
        cell->m_animations->AddHere(
            new CDaviMenuAnimationEditGridRef(this, CUnkStatics0x00497820::s_unk0x0065aa0c, true, true, false, 0));
    }
}
