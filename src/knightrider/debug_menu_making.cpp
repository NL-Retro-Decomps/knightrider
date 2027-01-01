// The constructor of the debug menu. CDaviNiFontMgr is the game's name (from its RTTI), the other names of this file are
// ours; debug_menu.h says it for the rest.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "debug_menu.h"
#include "screen_bitmap.h"

void Unk0x004de4d0(const char* p_text); // leaf_methods_three.cpp: adds it to the error log

// The names of a font and of its file.
// GLOBAL: KNIGHTRIDER 0x00631dd8
const char* g_debugFont = "Headache";

// GLOBAL: KNIGHTRIDER 0x00631ddc
const char* g_debugFontFile = "Headache.ini";

class CUnkHeld : public CDaviRC {};

// A font.
class CUnkMenuFont : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

class CUnkLoadedFont;

// What finds a font, and loads it where it is not there yet.
class CUnkFontRows {
public:
    CUnkLoadedFont* Unk0x00486f70(const DaviString& p_name, void* p_application); // font_row_finding.cpp
};

struct CUnkNamedEntry;

class CUnkNamedRow {
public:
    CUnkNamedEntry* Unk0x00487080(const DaviString& p_name); // leaf_methods_three.cpp
};

class CDaviNiFontMgr : public CDaviRC {
public:
    CDaviNiFontMgr(); // member_constructors2.cpp

    DaviArray<CDaviRCPtr<CDaviRC> > m_fonts; // 0x08
};

class CUnkTitledPanel {
public:
    void Unk0x00420e30(const DaviString& p_title, int p_unk); // string_holders.cpp
};

// The application, as far as the menu uses it.
class CUnkMenuFonts {
public:
    CDaviRCPtr<CUnkMenuFont> Unk0x00484510(const DaviString& p_name); // menu_settings.cpp

    char m_unk0x00[0xe4];
    CUnkBitmapRow m_bitmaps; // 0xe4
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// The counting of a CDaviRC, with the deleting in place.
class CUnkInPlace {
public:
    virtual ~CUnkInPlace();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    __forceinline void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

// An assignment that has the deleting of the old object in place. The original has that in the constructor below for two
// pointers and for the bitmap, and a call (0x00401c20) for the others.
template <class T>
static __forceinline void TakeInPlace(CDaviRCPtr<T>& p_pointer, T* p_object)
{
    if (p_object) {
        p_object->AddRef();
    }
    if (p_pointer.Get()) {
        reinterpret_cast<CUnkInPlace*>(p_pointer.Get())->Release();
    }
    *reinterpret_cast<T**>(&p_pointer) = p_object;
}

template <class T>
static __forceinline void TakeInPlace(CDaviRCPtr<T>& p_pointer, const CDaviRCPtr<T>& p_other)
{
    if (p_other.Get()) {
        p_other->AddRef();
    }
    if (p_pointer.Get()) {
        reinterpret_cast<CUnkInPlace*>(p_pointer.Get())->Release();
    }
    *reinterpret_cast<T**>(&p_pointer) = p_other.Get();
}

// The same for the pointer to the bitmap, and for its end.
template <>
inline CDaviRCPtr<CDaviNiScreenPolyBitmap>::~CDaviRCPtr()
{
    if (m_object) {
        reinterpret_cast<CUnkInPlace*>(m_object)->Release();
    }
}

// Writes to the error log what the program is, then makes the menu: its font, which is loaded from a file when the
// application does not have it, its first page and its bitmap.
// FUNCTION: KNIGHTRIDER 0x004212c0
CDebugMenuState::CDebugMenuState(const DaviString& p_title, CUnkStepInfo* p_info)
    : CDaviGameState(0, CDaviRCPtr<CUnkHeld>()), m_unk0x30(0), m_unk0x3c(0), m_unk0x40(0), m_backDown(0), m_onDown(0),
      m_secondDown(0), m_thirdDown(0), m_firstDown(0), m_zeroDown(0), m_first(true), m_window(0), m_time(0.0f)
{
    Unk0x004de4d0(DaviString::Format("Build Description: %s", p_title.Text()).Text());
    // The original has the date and the time of its own build here, LIKELY from __DATE__ and __TIME__.
    Unk0x004de4d0(DaviString::Format("Build Date & Time: %s %s \n \n", "Oct 23 2002", "14:08:31").Text());
    CUnkMenuFonts* application = reinterpret_cast<CUnkMenuFonts*>(p_info->Application());
    m_flags |= 1;
    m_fonts = new CDaviNiFontMgr;
    m_font = application->Unk0x00484510(g_debugFont);
    if (!m_font.Get()) {
        reinterpret_cast<CUnkFontRows*>(m_fonts.Get())->Unk0x00486f70(g_debugFontFile, p_info->m_application);
        TakeInPlace(m_font, reinterpret_cast<CUnkMenuFont*>(
            reinterpret_cast<CUnkNamedRow*>(m_fonts.Get())->Unk0x00487080(g_debugFont)));
    }
    m_smallFont = application->Unk0x00484510("Adventure_Small");
    m_root = new CDebugMenuItem("");
    reinterpret_cast<CUnkTitledPanel*>(m_root.Get())->Unk0x00420e30(p_title, reinterpret_cast<int>(&m_font));
    TakeInPlace(m_list, m_root);
    m_time = p_info->Time();
    // The getter Application was found by trying variants: it puts the loading where the original has it.
    TakeInPlace(m_bitmap,
        reinterpret_cast<CUnkMenuFonts*>(p_info->Application())->m_bitmaps.Unk0x0048b6a0(
            reinterpret_cast<CUnk0x004844c0*>(p_info->Application())->Unk0x004844c0("menu.tga", "bitmaps"),
            CUnkScreenRect(0.0f, 1.0f, 1.0f, 0.0f), CUnkColour(1.0f, 1.0f, 1.0f, 1.0f)));
}
