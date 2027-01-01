// The making and the end of a bitmap on the screen. CDaviNiScreenPolyBitmap is the game's name (from its RTTI), the
// others are ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "screen_bitmap.h"

struct IniEntry;
class CDaviIniFile;

template <class T>
class DaviArray;

// The linker kept one copy of these for all rows of numbers and pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // 0x00517fb0, row_appends.cpp
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free); // 0x004b3c10, ini_file.cpp
};

struct CUnkSizes {
    CUnkSizes() : m_items(0), m_count(0), m_capacity(0) {}

    void Add(const unsigned int& p_size)
    {
        reinterpret_cast<DaviArray<CDaviIniFile*>*>(this)->Add(reinterpret_cast<CDaviIniFile* const&>(p_size));
    }

    unsigned int* m_items;   // 0x00
    unsigned int m_count;    // 0x04
    unsigned int m_capacity; // 0x08
};

// Of the two rows the original clears one by a call and has the other in place.
struct CUnkWidths : public CUnkSizes {
    ~CUnkWidths() { operator delete(m_items); }
};

struct CUnkHeights : public CUnkSizes {
    ~CUnkHeights() { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(true); }
};

// The next two are this same bitmap: 0x0048b060 and 0x0048b240 are defined under these names in other files, and the
// calls only pair when the names are the same.
class CUnkTiledBitmap {
public:
    void Unk0x0048b060(const CUnkSizes* p_widths, const CUnkSizes* p_heights); // bitmap_tiling.cpp: makes the tiles
};

class CUnkCellGrid {
public:
    void Unk0x0048b240(); // part_array_adds.cpp: adds the tiles to the row of its camera
};

class CUnkQuad0x0048ac50 {
public:
    void Unk0x0048ac50(CUnkPlainColour p_colour); // quad_and_compare_helpers.cpp
};

class CUnk0x0048ac10 {
public:
    void Unk0x0048ac10(float p_value); // leaf_methods_three.cpp
};

class CUnk0x0048aff0 {
public:
    ~CUnk0x0048aff0(); // sibling_shapes.cpp: the end of a tile
};

void Unk0x004a8fc0(const int* p_first, const int* p_last, int* p_to); // tiny_methods.cpp

extern const float g_unk0x0060e420; // 1.0

// Cuts a length into parts whose sizes are powers of two, the largest first and at most 256.
static inline void Cut(unsigned int p_length, CUnkSizes& p_sizes)
{
    for (int bit = 8; bit >= 0; bit--) {
        unsigned int size = 1 << bit;
        while (p_length >= size) {
            p_sizes.Add(size);
            p_length -= size;
        }
    }
}

static inline void SetColour(CDaviNiScreenPolyBitmap* p_bitmap, const CUnkPlainColour& p_colour)
{
    for (unsigned int row = 0; row < p_bitmap->m_rows; row++) {
        for (unsigned int column = 0; column < p_bitmap->m_columns; column++) {
            reinterpret_cast<CUnkQuad0x0048ac50*>(p_bitmap->Tile(row, column))->Unk0x0048ac50(p_colour);
        }
    }
}

static inline void SetAlpha(CDaviNiScreenPolyBitmap* p_bitmap, float p_alpha)
{
    if (p_alpha < 0.0f) {
        p_alpha = 0.0f;
    }
    else if (p_alpha > g_unk0x0060e420) {
        p_alpha = 1.0f;
    }
    for (unsigned int row = 0; row < p_bitmap->m_rows; row++) {
        for (unsigned int column = 0; column < p_bitmap->m_columns; column++) {
            reinterpret_cast<CUnk0x0048ac10*>(p_bitmap->Tile(row, column))->Unk0x0048ac10(p_alpha);
        }
    }
}

// VTABLE: KNIGHTRIDER 0x00610f30
// class CDaviNiScreenPolyBitmap

// FUNCTION: KNIGHTRIDER 0x0048ac90
CDaviNiScreenPolyBitmap::CDaviNiScreenPolyBitmap(const DaviString& p_name, const CDaviRCPtr<CUnkPicture>& p_picture,
                                                 const CUnkColour& p_colour, CUnkEngineObject* p_camera,
                                                 const CUnkScreenRect& p_rect, CUnkBitmapRow* p_row)
    : m_row(p_row), m_name(p_name), m_alpha(p_colour.m_alpha), m_camera(p_camera), m_added(false),
      m_picture(p_picture), m_angle(0.0f), m_place(p_rect.m_left, p_rect.m_bottom), m_aspect(1.3333334f)
{
    CUnkWidths widths;
    CUnkHeights heights;
    m_width = m_picture->m_widths[0];
    m_height = m_picture->m_heights[0];
    Cut(m_width, widths);
    Cut(m_height, heights);
    reinterpret_cast<CUnkTiledBitmap*>(this)->Unk0x0048b060(&widths, &heights);
    if (!m_added) {
        reinterpret_cast<CUnkCellGrid*>(this)->Unk0x0048b240();
    }
    m_added = true;
    Unk0x0048b450(p_rect);
    SetColour(this, p_colour.Plain());
    SetAlpha(this, p_colour.m_alpha);
}

// The pointers of the row need no end of their own; the original still works the first one out.
static inline void EndItems(CDaviNiScreenPolyBitmap** p_from, CDaviNiScreenPolyBitmap** p_end)
{
    for (; p_from != p_end; p_from++) {
    }
}

static __forceinline void Remove(CUnkBitmapRow* p_row, int p_index, int p_count)
{
    if (p_count) {
        CDaviNiScreenPolyBitmap** from = p_row->m_items + p_index + p_count;
        CDaviNiScreenPolyBitmap** end = p_row->m_items + p_row->m_count;
        Unk0x004a8fc0(reinterpret_cast<const int*>(from), reinterpret_cast<const int*>(end),
                      reinterpret_cast<int*>(p_row->m_items + p_index));
        EndItems(p_row->End() - p_count, p_row->End());
        p_row->m_count -= p_count;
    }
}

static inline void TakeOut(CUnkBitmapRow* p_row, CDaviNiScreenPolyBitmap* p_bitmap)
{
    for (int i = 0; i < p_row->m_count; i++) {
        CDaviNiScreenPolyBitmap* item = p_row->m_items[i];
        if (item == p_bitmap) {
            item->m_row = 0;
            Remove(p_row, i, 1);
            break;
        }
    }
}

// SYNTHETIC: KNIGHTRIDER 0x0048aed0
// CDaviNiScreenPolyBitmap::`scalar deleting destructor'

inline CDaviNiScreenPolyBitmap::~CDaviNiScreenPolyBitmap()
{
    if (m_row) {
        TakeOut(m_row, this);
    }
    for (unsigned int row = 0; row < m_rows; row++) {
        for (unsigned int column = 0; column < m_columns; column++) {
            // Without this test, which the delete repeats, other registers are chosen. Found by searching.
            if (Tile(row, column)) {
                delete reinterpret_cast<CUnk0x0048aff0*>(Tile(row, column));
            }
        }
    }
    if (m_tiles) {
        delete[] m_tiles;
    }
}
