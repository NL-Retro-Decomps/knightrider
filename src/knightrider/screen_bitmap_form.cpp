// A window of text on the screen: bitmaps, and lines of text that can scroll. CDaviNiTextWindow and
// CDaviNiScreenPolyBitmap are the game's names (from its RTTI), the others are ours. That these functions belong to
// CDaviNiTextWindow is CONFIRMED: 0x00403650 makes one with the constructor 0x0048bad0, which sets the vtable
// 0x00610f3c, and calls 0x0048bc60 and 0x0048c980 on it; 0x0048c510 and 0x0048c730 use the same members.
// Other files describe the same class as CUnkLazyPage (counted_constructors_two.cpp), CUnkWindowOfTexts
// (text_window_destructor.cpp), CUnkMovedForm (screen_form_moving.cpp), CUnkTimedList (timed_item_update.cpp),
// CUnkViewList (calls_and_marks.cpp) and CUnkEventLines (camera_property_static.cpp).
// CDaviGameState and CFixedProperty stand in for the classes whose pointer functions the original shares.

// The deleting is a call for some objects and in place for others.
#define DAVI_RC_CALLS_DELETE_THIS
#define SCREEN_BITMAP_RELEASE_IN_PLACE
#include "davi_array.h"
#include "screen_bitmap.h"

extern const float g_unk0x0060e420; // 1.0
extern const float g_unk0x00610d80; // 0.0333, screen_bitmap_finding.cpp

class CUnkWholeRelease : public CDaviRC {
public:
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_unk); // leaf_methods_three.cpp: sets the text, here the one it has
};

// A line of the window. The real class is CDaviNiFontText: 0x0048bf90 makes the lines with its constructor 0x004870d0
// (vtable 0x00610ed8; CUnkFontLine in font_text_destructors.cpp). It has the name of CDaviGameState here, because the
// original shares the functions of the pointers to both.
class CDaviGameState : public CUnkWholeRelease {
public:
    CDaviGameState();

    void SetPlace(const CUnkScreenPoint& p_place)
    {
        if (!(p_place == m_place)) {
            m_place = p_place;
            m_changed = true;
            reinterpret_cast<CUnkCallee0x00488630*>(this)->Unk0x00488630(&m_text);
        }
    }
    void SetColour(const CUnkColour& p_colour)
    {
        if (!(p_colour == m_colour)) {
            m_colour = p_colour;
            m_changed = true;
            reinterpret_cast<CUnkCallee0x00488630*>(this)->Unk0x00488630(&m_text);
        }
    }

    char m_unk0x08[0x10 - 0x08];
    CUnkScreenPoint m_place; // 0x10
    char m_unk0x18[0x1c - 0x18];
    DaviString m_text; // 0x1c
    char m_unk0x20[0x4c - 0x20];
    CUnkColour m_colour; // 0x4c
    char m_unk0x5c[0x68 - 0x5c];
    bool m_changed; // 0x68
    bool m_inView;  // 0x69
    char m_unk0x6a[0x6c - 0x6a];
    int m_id; // 0x6c
};

// The copy is a function of its own here (game_state_tree.cpp).
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class NiNode;

// The pointer with which a search starts: its functions are all calls.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();                                             // 0x0043b940
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other); // 0x0043b5a0

    CFixedProperty* m_object;
};

struct CUnkFoundLine {
    CUnkFoundLine() : m_pointer(0) {}
    ~CUnkFoundLine() { reinterpret_cast<CDaviRCPtr<CFixedProperty>&>(m_pointer).~CDaviRCPtr<CFixedProperty>(); }
    void operator=(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CFixedProperty>&>(m_pointer) =
            reinterpret_cast<const CDaviRCPtr<CFixedProperty>&>(p_other);
    }

    CDaviRCPtr<NiNode> m_pointer;
};

// What a search gives, of which only the release differs: here the deleting is a call.
struct CUnkMarkedLine {
    CUnkMarkedLine(const CUnkFoundLine& p_found)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_found));
    }
    ~CUnkMarkedLine()
    {
        if (m_line) {
            m_line->CDaviRC::Release();
        }
    }
    CDaviGameState* operator->() const { return m_line; }

    CDaviGameState* m_line;
};

// What finds the file of a name, and keeps the bitmaps. STRONGLY SUPPORTED: it is CDaviNiApplication, whose vtable has
// 0x004843a0 (data_folder_paths.cpp) at 0xd0; 0x004844c0 calls that place on the application too. The row at 0xe4 is
// m_purge in ni_application.h.
class CUnkScreen {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4();
    virtual void va8(), vac(), vb0(), vb4(), vb8(), vbc(), vc0(), vc4(), vc8(), vcc();
    virtual DaviString Unk0xd0(const DaviString& p_name, const DaviString& p_folder);

    char m_unk0x04[0xe4 - 0x04];
    CUnkBitmapRow m_bitmaps; // 0xe4
};

// The file of a bitmap.
static inline DaviString BitmapPath(CUnkScreen* p_screen, const DaviString& p_name)
{
    DaviString folder("Bitmaps");
    DaviString path = p_screen->Unk0xd0(p_name, folder);
    return path;
}

class CUnkRowObject;

// The linker kept one copy of this for all rows of counted pointers (row_growth_and_walks.cpp).
template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity);
};

struct CUnkHeldBitmaps {
    void Add(const CDaviRCPtr<CDaviNiScreenPolyBitmap>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CDaviNiScreenPolyBitmap>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviNiScreenPolyBitmap>* m_items; // 0x00
    int m_count;                                  // 0x04
    int m_capacity;                               // 0x08
};

// As 0x0048ac50 and 0x0048ac10, which the original has in place here.
static inline void SetTileColour(CUnkTile* p_tile, float p_red, float p_green, float p_blue)
{
    for (int i = 0; i < 4; i++) {
        p_tile->m_shape->m_colours[i].m_red = p_red;
        p_tile->m_shape->m_colours[i].m_green = p_green;
        p_tile->m_shape->m_colours[i].m_blue = p_blue;
    }
    p_tile->m_shape->m_flags |= 2;
}

static inline void SetTileAlpha(CUnkTile* p_tile, float p_alpha)
{
    CUnkTileState* state = p_tile->m_state;
    state->m_alpha = p_alpha;
    state->m_changes++;
    for (int i = 0; i < 4; i++) {
        p_tile->m_shape->m_colours[i].m_alpha = p_alpha;
    }
    p_tile->m_shape->m_flags |= 2;
}

static inline void SetColour(CDaviNiScreenPolyBitmap* p_bitmap, const CUnkColour& p_colour)
{
    for (unsigned int row = 0; row < p_bitmap->m_rows; row++) {
        for (unsigned int column = 0; column < p_bitmap->m_columns; column++) {
            SetTileColour(p_bitmap->Tile(row, column), p_colour.m_red, p_colour.m_green, p_colour.m_blue);
        }
    }
}

static inline void SetAlpha(CDaviNiScreenPolyBitmap* p_bitmap, float p_alpha)
{
    if (p_alpha < 0.0f) {
        p_alpha = 0.0f;
    }
    else if (p_alpha > g_unk0x0060e420) {
        p_alpha = g_unk0x0060e420;
    }
    for (unsigned int row = 0; row < p_bitmap->m_rows; row++) {
        for (unsigned int column = 0; column < p_bitmap->m_columns; column++) {
            SetTileAlpha(p_bitmap->Tile(row, column), p_alpha);
        }
    }
}

class CUnkFont : public CDaviRC {};

class CDaviNiTextWindow {
public:
    void Unk0x0048bc60(CUnkScreen* p_screen, const DaviString& p_bitmap, const CDaviRCPtr<CUnkFont>& p_font,
                       int p_shown, CUnkScreenRect p_rect, float p_size, bool p_scrolls);
    void Unk0x0048c510();
    void Unk0x0048c730(int p_lines);
    void Unk0x0048c980(CUnkColour p_colour);

    CDaviRCPtr<CDaviGameState> Find(int p_id) const
    {
        CUnkFoundLine found;
        int count = m_lineCount;
        for (int i = 0; i < count; i++) {
            if (m_lines[i]->m_id == p_id) {
                found = m_lines[i];
            }
        }
        return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(found);
    }
    CUnkMarkedLine FindMarked(int p_id) const
    {
        CUnkFoundLine found;
        int count = m_lineCount;
        for (int i = 0; i < count; i++) {
            if (m_lines[i]->m_id == p_id) {
                found = m_lines[i];
            }
        }
        return found;
    }

    // Takes the height of a number of lines off the place of every line. 0x0048c3d0 does the same.
    void Move(int p_lines)
    {
        if (p_lines) {
            float way = p_lines * m_lineHeight;
            for (int i = 0; i < m_order.Count(); i++) {
                CDaviRCPtr<CDaviGameState> line = Find(m_order[i]);
                CUnkScreenPoint place = line->m_place;
                place.m_y -= way;
                line->SetPlace(place);
            }
        }
    }
    // Marks the lines that are in view. 0x0048c2e0 does the same.
    void Mark()
    {
        int count = m_order.Count();
        for (int i = 0; i < count; i++) {
            bool inView = i >= m_first && i < m_shown + m_first;
            CUnkMarkedLine line = FindMarked(m_order[i]);
            line->m_inView = inView;
        }
    }

    char m_unk0x00[0x0c];                // a CDaviRC, and from 0x08 to 0x5c a CDaviNiFontTextMgr with the lines
    CDaviRCPtr<CDaviGameState>* m_lines; // 0x0c
    int m_lineCount;                     // 0x10
    char m_unk0x14[0x5c - 0x14];
    CUnkHeldBitmaps m_bitmaps; // 0x5c
    char m_unk0x68[0x74 - 0x68];
    CUnkColour m_colour;         // 0x74
    int m_shown;                 // 0x84: how many lines are in view
    float m_lineHeight;          // 0x88
    CDaviRCPtr<CUnkFont> m_font; // 0x8c: that it is a font is SPECULATIVE
    bool m_ready;                // 0x90
    float m_size;                // 0x94
    bool m_scrolls;              // 0x98
    DaviArray<int> m_order;      // 0x9c: the numbers of the lines
    int m_first;                 // 0xa8: the first line in view
    CUnkScreenRect m_rect;       // 0xac
};

// Sets the window up, with a bitmap behind it when a name is given.
// FUNCTION: KNIGHTRIDER 0x0048bc60
void CDaviNiTextWindow::Unk0x0048bc60(CUnkScreen* p_screen, const DaviString& p_bitmap,
                                   const CDaviRCPtr<CUnkFont>& p_font, int p_shown, CUnkScreenRect p_rect,
                                   float p_size, bool p_scrolls)
{
    m_font = p_font;
    m_lineHeight = g_unk0x00610d80 * p_size;
    m_size = p_size;
    m_rect = p_rect;
    m_scrolls = p_scrolls;
    if (p_shown < 1) {
        m_shown = 1;
    }
    else {
        m_shown = p_shown;
    }
    if (p_bitmap.Length() != 0) {
        DaviString path = BitmapPath(p_screen, p_bitmap);
        CDaviRCPtr<CDaviNiScreenPolyBitmap> bitmap;
        bitmap = p_screen->m_bitmaps.Unk0x0048b6a0(path, m_rect, CUnkColour(1.0f, 1.0f, 1.0f, 1.0f));
        if (bitmap.Get()) {
            m_bitmaps.Add(bitmap);
        }
    }
    m_ready = true;
}

// Scrolls back to the first line.
// FUNCTION: KNIGHTRIDER 0x0048c510
void CDaviNiTextWindow::Unk0x0048c510()
{
    if (m_order.Count() && m_scrolls) {
        int first = m_first;
        m_first = 0;
        Move(first);
        Mark();
    }
}

// Scrolls a number of lines, as far as there are any.
// FUNCTION: KNIGHTRIDER 0x0048c730
void CDaviNiTextWindow::Unk0x0048c730(int p_lines)
{
    int count = m_order.Count();
    if (count && m_scrolls) {
        int first = m_first;
        m_first = first + p_lines;
        if (m_first < 0) {
            m_first = 0;
        }
        if (m_first > count - 1) {
            m_first = count - 1;
        }
        Move(first - m_first);
        Mark();
    }
}

// Gives the lines and the bitmaps a colour.
// FUNCTION: KNIGHTRIDER 0x0048c980
void CDaviNiTextWindow::Unk0x0048c980(CUnkColour p_colour)
{
    int count = m_lineCount;
    for (int i = 0; i < count; i++) {
        m_lines[i]->SetColour(p_colour);
    }
    for (int j = 0; j < m_bitmaps.m_count; j++) {
        if (m_bitmaps.m_items[j].Get()) {
            SetColour(m_bitmaps.m_items[j].Get(), p_colour);
            SetAlpha(m_bitmaps.m_items[j].Get(), p_colour.m_alpha);
        }
    }
    m_colour = p_colour;
}
