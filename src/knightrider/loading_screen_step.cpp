// The window that shows how far a level is loaded. CAppMenuWindowLoadingScreen, CAppMenuWindowInGame,
// CAppGameStateLoading, CAppGameState and CDaviGameState are the game's names (from its RTTI), the others are ours.

#include "int_property.h"

// GLOBAL: KNIGHTRIDER 0x006331e8
// ??_R0?AVCAppGameStateLoading@@@8

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa78; // the type CDaviMenuControlSlider, of name_links.cpp
extern CUnk0x0051e0a0 g_unk0x0065a898; // the type CDaviMenuControlButton, of name_links.cpp

struct CUnkTypeRecord {
    const char* m_name;
    const CUnkTypeRecord* m_base; // 0x04
};

class CUnkControl {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34();
    virtual void V38();
    virtual const CUnkTypeRecord* GetType() const; // vtable+0x3c
    virtual void V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74();
    virtual void V78(), V7c(), V80(), V84(), V88();
    // vtable+0x8c, 0x0049a3c0 in the slider and the button: sets the property at 0x148, whose value is at 0x176. LIKELY it shows the
    // control or lets it be used.
    virtual void Unk0x8c(bool p_on);

    bool IsKindOf(const void* p_type) const
    {
        const CUnkTypeRecord* type = GetType();
        while (type) {
            if (type == p_type) {
                return true;
            }
            type = type->m_base;
        }
        return false;
    }
};

inline CUnkControl* CastControl(const void* p_type, CUnkControl* p_control)
{
    return p_control ? (p_control->IsKindOf(p_type) ? p_control : 0) : 0;
}

// CDaviMenuControlSlider
class CUnkSlider : public CUnkControl {
public:
    char m_unk0x04[0x404 - 0x04];
    int m_range;                // 0x404
    CUnkIntProperty m_position; // 0x408
};

// CDaviMenuControlButton
class CUnkButton : public CUnkControl {
public:
    char m_unk0x04[0x176 - 0x04];
    bool m_unk0x176; // the value that vtable+0x8c sets
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();
};

class CAppGameState : public CDaviGameState {
};

class CAppGameStateLoading : public CAppGameState {
public:
    char m_unk0x04[0x3c - 0x04];
    float m_part; // 0x3c: how much is loaded, of one
    char m_unk0x40[0x44 - 0x40];
    bool m_ready; // 0x44
};

struct CUnkWindowStep {
    char m_unk0x00[0x10];
    CDaviGameState* m_state; // 0x10

    // Only serves the match: with the member read directly the function falls to 98.24%.
    CDaviGameState* State() const { return m_state; }
};

class CAppMenuWindowInGame {
public:
    void Unk0x004a5d60(void* p_unk); // object_factories.cpp: the step of a window
};

class CAppMenuWindowLoadingScreen {
public:
    void Unk0x0041bfb0(CUnkWindowStep* p_step);

    CUnkSlider* Slider() const { return static_cast<CUnkSlider*>(CastControl(&g_unk0x0065aa78, m_slider)); }
    CUnkButton* Button() const { return static_cast<CUnkButton*>(CastControl(&g_unk0x0065a898, m_button)); }

    // The fields of 0x0041b690 (object_factories.cpp): "SldProgress" at 0x310 and "BtnContinu" at 0x324, each with the
    // pointer to its control at +0x08.
    char m_unk0x00[0x318];
    CUnkControl* m_slider; // 0x318
    char m_unk0x31c[0x32c - 0x31c];
    CUnkControl* m_button; // 0x32c
};

// Puts the slider as far as the loading is, and sets the property of the button (0x148) when the state is ready and it is
// not set yet. As in the original, no cast is checked for 0 before its result is used.
// FUNCTION: KNIGHTRIDER 0x0041bfb0
void CAppMenuWindowLoadingScreen::Unk0x0041bfb0(CUnkWindowStep* p_step)
{
    CAppGameStateLoading* state = dynamic_cast<CAppGameStateLoading*>(p_step->State());
    int range = Slider()->m_range;
    float part = state->m_part;
    Slider()->m_position.Set(static_cast<int>(range * part));
    if (!Button()->m_unk0x176 && state->m_ready) {
        Button()->Unk0x8c(true);
    }
    reinterpret_cast<CAppMenuWindowInGame*>(this)->Unk0x004a5d60(p_step);
}
