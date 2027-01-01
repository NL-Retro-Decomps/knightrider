// A character that is chosen in the form where the player enters a name. CFormEnterName is the game's name (from its
// RTTI), and so is CDaviMenuControlEditGrid (from its type record); the other names are ours.

#include "davi_string.h"
#include "form_choice_controls.h"

class CDaviMenuControlEditGrid {
public:
    void Unk0x00499340(char p_character); // form_button_texts.cpp: makes the cell of a character the current one

    DaviString Text() const { return m_text; }

    char m_unk0x00[0x3fa];
    char m_backSpace; // 0x3fa: the value of the property "BackSpace"; 0x00498ec0 takes a character away for it
    char m_unk0x3fb[0x4ec - 0x3fb];
    int m_length;      // 0x4ec: the value of the property "TextLength", the length of the longest text
    DaviString m_text; // 0x4f0
    char m_unk0x4f4[0x510 - 0x4f4];
    char m_typed; // 0x510: the character that was typed last
};

static inline CDaviMenuControlEditGrid* CastGrid(CDaviGameObject* p_object)
{
    return reinterpret_cast<CDaviMenuControlEditGrid*>(CastControl(&g_unk0x0065a938, p_object));
}

static inline CDaviMenuControlEditGrid* CastGridByCall(CDaviGameObject* p_object)
{
    return reinterpret_cast<CDaviMenuControlEditGrid*>(CastControlByCall(&g_unk0x0065a938, p_object));
}

class CUnk0x0053bb90 {
public:
    void Unk0x0053bb90(); // small_methods.cpp
};

class CUnkOptionForm {
public:
    void Unk0x005432c0(const DaviString& p_line); // toggle_command.cpp
};

class CFormEnterName : public CUnkFormSlots {
public:
    void Unk0x00542c40(void* p_sender);

    char m_unk0x04[0x2c8 - 0x04];
    CUnk0x0053bb90* m_sounds; // 0x2c8
    char m_unk0x2cc[0x2e8 - 0x2cc];
    CDaviGameObject* m_field; // 0x2e8
    char m_unk0x2ec[0x322 - 0x2ec];
    char m_done; // 0x322: LIKELY the character that ends the name (0x00542c40)
};

// The grid calls this for a typed character before it changes the name itself (0x00498ec0, through 0x00549af0). The
// character that ends the name calls vtable+0xb8 when there is a name. When there is none, the typed character becomes 0
// and vtable+0xec is called; LIKELY the 0 makes the grid stop, because 0x00498ec0 looks the character up again after this.
// The backspace character does nothing here. When the name has its full length, any other character makes the cell of the
// ending character the current one. When it has not, the name with the character behind it is tried as an option with a
// flag of two characters (0x005432c0; LIKELY a cheat code). That does not change the name: the grid adds the character
// afterwards.
// FUNCTION: KNIGHTRIDER 0x00542c40
void CFormEnterName::Unk0x00542c40(void* p_sender)
{
    if (CastGridByCall(m_field)->m_typed == m_done) {
        if (CastGridByCall(m_field)->Text().Length() > 0) {
            Unk0xb8();
        }
        else {
            CastGridByCall(m_field)->m_typed = 0;
            Unk0xec(0);
        }
    }
    else {
        char typed = CastGridByCall(m_field)->m_typed;
        if (typed != CastGrid(m_field)->m_backSpace) {
            if (CastGrid(m_field)->Text().Length() == CastGrid(m_field)->m_length) {
                // This local and `last` below give the order in which the original reads the members.
                char done = m_done;
                CastGrid(m_field)->Unk0x00499340(done);
                m_sounds->Unk0x0053bb90();
            }
            else {
                char last = CastGrid(m_field)->m_typed;
                reinterpret_cast<CUnkOptionForm*>(this)->Unk0x005432c0(CastGrid(m_field)->Text() + last);
                m_sounds->Unk0x0053bb90();
            }
        }
    }
}
