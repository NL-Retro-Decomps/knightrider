#ifndef FRAME_GRAPH_H
#define FRAME_GRAPH_H

// A graph that the application can show. STRONGLY SUPPORTED: of the number of frames per second. The only direct call
// of 0x00482ff0 is in 0x00484230 (table+0xb8 of CDaviNiApplication): right after the display of the rate (0x00480a50 of
// frame_statistics.cpp and 0x00480b90 of rate_display.cpp) it passes 1.0 divided by the float at 0x54 of the
// application, as an integer.
// 0x00482ff0 draws the mean of a number of values as a row of pixels, at most 60 of them, and marks a value that it is
// to reach. All names are ours; the class is named after its destructor in game_object_ends.cpp.

#include "node_pointer.h"

struct CUnkRgba;

// As in bit_picture.cpp: the picture, of NetImmerse. image_blit.cpp has the same class as CUnkSurface.
class CUnkPixelData {
public:
    CUnkRgba* At(unsigned int p_x, unsigned int p_y, unsigned int p_level); // 0x0058dcc0

    char m_unk0x00[0x30];
    unsigned int* m_widths; // 0x30: of each level
    char m_unk0x34[0x40 - 0x34];
    int m_pixelSize; // 0x40: in bytes
    int m_changes;   // 0x44
};

// The object at 0x08 of the application. STRONGLY SUPPORTED: the camera. 0x0047ef20 makes it with the constructor
// 0x0056f120, which 0x005717b0 calls for a "NiCamera" in a file (loader_registrations.cpp). 0x00483110 and 0x0047f190
// add the quads that they show to what it has at 0x180.
struct CUnkGraphOwner {
    char m_unk0x00[0x04];
    int m_refs; // 0x04
};

// What 0x00596f80 makes from the picture, LIKELY the texture.
struct CUnkGraphTexture {
    char m_unk0x00[0x04];
    int m_refs; // 0x04
    char m_unk0x08[0x3c - 0x08];
    bool m_unk0x3c; // 0x00482ff0 clears it for every value
};

// A pointer that counts.
template <class T>
struct CUnkGraphPointer {
    CUnkGraphPointer(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    T* m_object; // 0x00
};

class CUnkEndHolder {
public:
    CUnkEndHolder(CUnkGraphOwner* p_owner)
        : m_on(false), m_unk0x01(true), m_owner(p_owner), m_first(0), m_second(0), m_third(0), m_sum(0), m_count(0),
          m_limit(0)
    {
    }
    ~CUnkEndHolder(); // game_object_ends.cpp

    void Unk0x00482ff0(int p_value); // frame_graph_adding.cpp

    CUnkPixelData* Picture() const { return reinterpret_cast<CUnkPixelData*>(m_second.m_object); }

    bool m_on; // 0x00
    bool m_unk0x01;
    CUnkGraphPointer<CUnkGraphOwner> m_owner;   // 0x04
    CUnkGraphPointer<CUnkGraphTexture> m_first; // 0x08
    CDaviRCPtr<NiNode> m_second; // 0x0c: the picture. The type only serves the match: its constructor is a call
    CDaviRCPtr<NiNode> m_third;  // 0x10: the quad that shows the picture (0x00483110)
    int m_sum;                   // 0x14
    int m_count;                 // 0x18
    int m_limit;                 // 0x1c: more values than this make a row
    int m_height;                // 0x20: of the picture
    float m_unk0x24;             // 0x24: 0x00483110 puts the time of 0x00568a50 here
    int m_goal;                  // 0x28
};

#endif
