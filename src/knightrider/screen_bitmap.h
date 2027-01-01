#ifndef SCREEN_BITMAP_H
#define SCREEN_BITMAP_H

// A picture on the screen, cut into tiles. CDaviNiScreenPolyBitmap is the game's name (from its RTTI); members,
// functions and the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkPicture : public CUnkEngineObject {
public:
    char m_unk0x08[0x30 - 0x08];
    int* m_widths;  // 0x30
    int* m_heights; // 0x34
};

struct CUnkPlainColour {
    CUnkPlainColour(float p_red, float p_green, float p_blue) : m_red(p_red), m_green(p_green), m_blue(p_blue) {}

    float m_red;
    float m_green;
    float m_blue;
};

struct CUnkColour {
    CUnkColour(float p_red, float p_green, float p_blue, float p_alpha)
        : m_red(p_red), m_green(p_green), m_blue(p_blue), m_alpha(p_alpha)
    {
    }
    bool operator==(const CUnkColour& p_other) const
    {
        return m_red == p_other.m_red && m_green == p_other.m_green && m_blue == p_other.m_blue &&
               m_alpha == p_other.m_alpha;
    }
    CUnkPlainColour Plain() const { return CUnkPlainColour(m_red, m_green, m_blue); }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

struct CUnkScreenPoint {
    CUnkScreenPoint() {}
    CUnkScreenPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}
    bool operator==(const CUnkScreenPoint& p_other) const { return m_x == p_other.m_x && m_y == p_other.m_y; }

    float m_x; // 0x00
    float m_y; // 0x04
};

// Up is the larger y.
struct CUnkScreenRect {
    CUnkScreenRect() : m_left(0.0f), m_right(0.0f), m_top(0.0f), m_bottom(0.0f) {}
    CUnkScreenRect(float p_left, float p_right, float p_top, float p_bottom)
        : m_left(p_left), m_right(p_right), m_top(p_top), m_bottom(p_bottom)
    {
    }

    float m_left;   // 0x00
    float m_right;  // 0x04
    float m_top;    // 0x08
    float m_bottom; // 0x0c
};

struct CUnkVector; // screen_bitmap_placing.cpp

struct CUnkTileShape {
    char m_unk0x00[0x10];
    CUnkVector* m_places; // 0x10: of the four corners
    char m_unk0x14[0x18 - 0x14];
    CUnkColour* m_colours;  // 0x18: of the four corners
    unsigned short m_flags; // 0x1c
};

struct CUnkTileState {
    char m_unk0x00[0x50];
    float m_alpha; // 0x50
    int m_changes; // 0x54
};

struct CUnkTile {
    int m_unk0x00;
    CUnkPicture* m_picture; // 0x04
    CUnkTileShape* m_shape; // 0x08
    CUnkTileState* m_state; // 0x0c
};

class CDaviNiScreenPolyBitmap;

// The row of the bitmaps, which does not count them.
class CUnkBitmapRow {
public:
    // Gives the bitmap of a file, which is made the first time.
    CDaviRCPtr<CDaviNiScreenPolyBitmap> Unk0x0048b6a0(const DaviString& p_path, const CUnkScreenRect& p_rect,
                                                      CUnkColour p_colour); // screen_bitmap_finding.cpp

    int Find(const DaviString& p_path) const;  // screen_bitmap_finding.cpp
    void Add(CDaviNiScreenPolyBitmap* p_item); // screen_bitmap_finding.cpp
    CDaviNiScreenPolyBitmap** End() { return m_items + m_count; }

    CDaviNiScreenPolyBitmap** m_items; // 0x00
    int m_count;                       // 0x04
    int m_capacity;                    // 0x08
};

class CDaviNiScreenPolyBitmap : public CDaviRC {
public:
    CDaviNiScreenPolyBitmap(const DaviString& p_name, const CDaviRCPtr<CUnkPicture>& p_picture,
                            const CUnkColour& p_colour, CUnkEngineObject* p_camera, const CUnkScreenRect& p_rect,
                            CUnkBitmapRow* p_row);
    virtual ~CDaviNiScreenPolyBitmap();

    CUnkVector Unk0x0048b340(float p_x, float p_y, float p_z) const; // screen_bitmap_placing.cpp
    void Unk0x0048b450(const CUnkScreenRect& p_rect);                // screen_bitmap_placing.cpp
    void Unk0x0048b640(const CUnkScreenPoint& p_place);              // settings_steps.cpp

#ifdef SCREEN_BITMAP_RELEASE_IN_PLACE
    // For a file that has the deleting of a bitmap in place, and calls it for other objects.
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
#endif
    CUnkTile* Tile(unsigned int p_row, unsigned int p_column) const { return m_tiles[p_row * m_columns + p_column]; }
    const DaviString& Name() const { return m_name; }
    float Angle() const { return m_angle; }

    CUnkBitmapRow* m_row;                  // 0x08
    DaviString m_name;                     // 0x0c
    CUnkTile** m_tiles;                    // 0x10
    unsigned int m_columns;                // 0x14
    unsigned int m_rows;                   // 0x18
    float m_alpha;                         // 0x1c
    CDaviRCPtr<CUnkEngineObject> m_camera; // 0x20
    bool m_added;                          // 0x24: whether the tiles are in the row of its camera
    CDaviRCPtr<CUnkPicture> m_picture;     // 0x28
    CUnkScreenRect m_rect;                 // 0x2c
    int m_width;                           // 0x3c: of the picture
    int m_height;                          // 0x40
    float m_angle;                         // 0x44
    CUnkScreenPoint m_place;               // 0x48: what it is turned about
    float m_aspect;                        // 0x50
};

#endif
