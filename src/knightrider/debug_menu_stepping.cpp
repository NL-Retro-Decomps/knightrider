// What the debug menu does with the keys. CApplication, CDaviInputDevice and CDaviNiTextWindow are the game's names (from
// its RTTI), the other names of this file are ours; debug_menu.h says it for the rest.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "debug_menu.h"
#include "screen_bitmap.h"

class CDaviInputDevice;

class CApplication {
public:
    CDaviInputDevice* Unk0x0047db10(); // application.cpp
};

class CUnkNumberedOwner {
public:
    bool Unk0x004c69e0(int p_number); // leaf_methods_seven.cpp: whether that key is down
};

// Gives whether a key is newly down, and keeps whether it is down.
class CLeaf0x00421ca0 {
public:
    unsigned char Unk0x00421ca0(unsigned char p_unk1, unsigned char* p_unk2); // leaf_getters_50f.cpp
};

// A line of the menu.
class CUnkCounted : public CDaviRC {
public:
    virtual int V04(CUnkStepInfo* p_info);
    virtual int V08(CUnkStepInfo* p_info);
    virtual int V0c(CUnkStepInfo* p_info);
};

// A counted pointer as the cursor gives it.
class CUnkCountedRef {
public:
    CUnkCountedRef(const CUnkCountedRef& p_other);
    ~CUnkCountedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCounted* m_object; // 0x00
};

// CUnkCursor and CUnkRing are CDebugMenuItem, under the names of the files that have these functions.
class CUnkCursor {
public:
    CUnkCountedRef Unk0x00420c00(); // small_tables.cpp: the line that is chosen
};

struct CUnkRingEntry : public CDaviRC {};

class CUnkRing {
public:
    CDaviRCPtr<CUnkRingEntry> Unk0x00420b60(); // small_searches.cpp: one on
    CDaviRCPtr<CUnkRingEntry> Unk0x00420bb0(); // small_searches.cpp: one back
};

class CUnkPageStepper {
public:
    void Unk0x00421cd0(int p_step); // calls_and_marks.cpp
};

// The functions of the window of texts, which the files that have them describe with several classes.
class CUnkMovedForm {
public:
    void Unk0x0048be60(const CUnkScreenPoint& p_place); // screen_form_moving.cpp
};

class CUnkEventLines {
public:
    void Unk0x0048bf90(const DaviString& p_line); // camera_property_static.cpp
};

class CDaviNiTextWindow {
public:
    void Unk0x0048c510();            // screen_bitmap_form.cpp
    void Unk0x0048c730(int p_lines); // screen_bitmap_form.cpp
};

// The number of the next line that the debug menu adds to the window.
// GLOBAL: KNIGHTRIDER 0x00659450
int g_unk0x00659450;

inline bool CDebugMenuState::Pressed(CUnkNumberedOwner* p_device, int p_key, unsigned char* p_down)
{
    return reinterpret_cast<CLeaf0x00421ca0*>(this)->Unk0x00421ca0(p_device->Unk0x004c69e0(p_key), p_down);
}

// The keys 0x5e and 0x63 step back and on in the list, 0x1b, 0x60 and 0x61 call the three functions of the chosen line.
// In the first step no key counts (LIKELY it may still be down from before). Key 0 is only followed. The window of texts
// is used along with the keys: it scrolls, gets a line "buf0", "buf1" and so on, goes to another place, or back to its
// first line (0x0048c510). It scrolls against the list: a step back adds 1 to the number of its first line (0xa8, in
// 0x0048c730), a step on takes 1 off.
// FUNCTION: KNIGHTRIDER 0x00421840
void CDebugMenuState::Unk0x00421840(CUnkStepInfo* p_info)
{
    int step = 0;
    CUnkNumberedOwner* device = reinterpret_cast<CUnkNumberedOwner*>(p_info->m_application->Unk0x0047db10());
    bool back = Pressed(device, 0x5e, &m_backDown) && !m_first;
    bool on = Pressed(device, 0x63, &m_onDown) && !m_first;
    bool second = Pressed(device, 0x60, &m_secondDown) && !m_first;
    bool third = Pressed(device, 0x61, &m_thirdDown) && !m_first;
    bool first = Pressed(device, 0x1b, &m_firstDown) && !m_first;
    Pressed(device, 0, &m_zeroDown);
    m_first = false;
    if (back) {
        reinterpret_cast<CUnkRing*>(m_list.Get())->Unk0x00420bb0();
        reinterpret_cast<CDaviNiTextWindow*>(&m_window)->Unk0x0048c730(1);
    }
    if (on) {
        reinterpret_cast<CDaviNiTextWindow*>(&m_window)->Unk0x0048c730(-1);
        reinterpret_cast<CUnkRing*>(m_list.Get())->Unk0x00420b60();
    }
    CUnkCountedRef chosen = reinterpret_cast<CUnkCursor*>(m_list.Get())->Unk0x00420c00();
    if (chosen.m_object) {
        if (first) {
            reinterpret_cast<CUnkEventLines*>(&m_window)->Unk0x0048bf90(DaviString::Format("buf%d", g_unk0x00659450++));
            step = chosen.m_object->V04(p_info);
        }
        if (second) {
            reinterpret_cast<CUnkMovedForm*>(&m_window)->Unk0x0048be60(CUnkScreenPoint(0.1f, 0.1f));
            step = chosen.m_object->V08(p_info);
        }
        if (third) {
            reinterpret_cast<CDaviNiTextWindow*>(&m_window)->Unk0x0048c510();
            step = chosen.m_object->V0c(p_info);
        }
    }
    reinterpret_cast<CUnkPageStepper*>(this)->Unk0x00421cd0(step);
}
