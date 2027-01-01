// Shows a rate as three digits (0x00480b90), and starts the statistics behind it (0x0047ffe0). LIKELY the number of
// frames per second in a corner of the screen: 0x00480a50 (frame_statistics.cpp) works it out from the time of each
// frame, and 0x0047fcc0 puts the digits at 0.9 and 0.935. The names that start with Ni are the engine's, from the
// program's RTTI; the others are ours.

#include <string.h>

#include "davi_memory.h"

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

// An object that counts its own references, released by the function at 0x00403d90.
class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp
};

// What the drawn objects and their properties share.
class CUnkRateCounted {
public:
    virtual ~CUnkRateCounted();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer. The original has the release in place in some spots and calls it in others.
template <class T>
class CUnkRatePointer {
public:
    CUnkRatePointer() : m_object(0) {}

    __forceinline void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    __forceinline void SetByCall(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    T* operator->() const { return m_object; }
    operator T*() const { return m_object; }

    T* m_object; // 0x00
};

// A property of a drawn object, of which there is one of each kind.
class CUnkRateProperty : public CUnkRateCounted {
public:
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual int Kind(); // vtable+0x2c

    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
    int m_unk0x18;          // 0x18
    int m_unk0x1c;          // 0x1c
};

class CUnkStopped {
public:
    void Unk0x0058ff70(); // the engine's; LIKELY lets go of all properties, as each is set again after it (0x00480b90)
};

// The properties of a drawn object, by kind.
class CUnkRateLook {
public:
    void Clear() { reinterpret_cast<CUnkStopped*>(this)->Unk0x0058ff70(); }

    __forceinline void Set(CUnkRateProperty* p_property)
    {
        if (p_property) {
            m_properties[p_property->Kind()] = p_property;
        }
    }

    __forceinline void SetByCall(CUnkRateProperty* p_property)
    {
        if (p_property) {
            m_properties[p_property->Kind()].SetByCall(p_property);
        }
    }

    __forceinline void SetTexture(CUnkRateProperty* p_property)
    {
        if (p_property) {
            reinterpret_cast<CUnk0x00517f80*>(&m_properties[p_property->Kind()])
                ->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_property));
        }
    }

    char m_unk0x00[0x08];
    CUnkRatePointer<CUnkRateProperty> m_properties[1]; // 0x08
};

struct CUnkUv {
    float m_u;
    float m_v;
};

extern CUnkUv g_unk0x0065a4f0[4]; // small_fills.cpp: the corners of a texture

struct CUnkRateColour {
    CUnkRateColour() : m_red(0.0f), m_green(0.0f), m_blue(0.0f), m_alpha(0.0f) {}
    CUnkRateColour(float p_red, float p_green, float p_blue, float p_alpha)
        : m_red(p_red), m_green(p_green), m_blue(p_blue), m_alpha(p_alpha)
    {
    }

    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

struct CUnkRatePoint {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTriple3;
struct CUnkPicturePlace;
struct CUnkVector4;

// LIKELY the engine's flat shape on the screen (see screen_polygon_item.cpp): 0x00480840 makes it from four corners.
class NiScreenPolygon : public CUnkRateCounted {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's

    CUnkRateLook* m_look; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
};

class CUnkPixelData;
CUnkPixelData* Unk0x004802e0(const unsigned short* p_rows, unsigned short p_width); // bit_picture.cpp

struct CUnkRateMap {
    char m_unk0x00[0x0c];
    int m_clamp; // 0x0c
};

// LIKELY the engine's NiTexturingProperty: its constructor makes a NiTexturingProperty::Map (vtable 0x0060e550).
class CUnkRateTexture {
public:
    CUnkRateTexture(CUnkPixelData* p_pixels); // 0x0059f750

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    char m_unk0x00[0x24];
    CUnkRateMap** m_maps; // 0x24
    char m_unk0x28[0x3c - 0x28];
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();

    unsigned short m_flags; // 0x14
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

// NiZBufferProperty in the program's RTTI (vtable 0x0060e468); the name here is that of lazy_properties.cpp.
class CUnkPropertyA : public CUnkNiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp

    int m_unk0x18; // 0x18
};

// NiVertexColorProperty in the program's RTTI (vtable 0x0060e4d8); the name here is that of lazy_properties.cpp.
class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

inline void SetFlag(void* p_property, bool p_set, unsigned char p_bit)
{
    reinterpret_cast<CUnkPropertyA*>(p_property)->Unk0x004bf8f0(p_set, p_bit);
}

inline void SetField(void* p_property, unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
{
    reinterpret_cast<CUnkBitField*>(p_property)->Unk0x00403db0(p_value, p_mask, p_shift);
}

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetFlag(this, false, 0);
        SetField(this, 6, 0xf, 1);
        SetField(this, 7, 0xf, 5);
        SetFlag(this, false, 9);
        SetField(this, 0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // As in pooled_deleting_destructors.cpp: the linker keeps one destructor of all files that write it out.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// The digits as rows of bits, and an empty one.
// GLOBAL: KNIGHTRIDER 0x00637db4
unsigned short g_unk0x00637db4[11][16] = {
    {0x003c, 0x007e, 0x00e7, 0x00c3, 0x00c3, 0x00c3, 0x00c3, 0x00c3,
        0x00c3, 0x00c3, 0x00c3, 0x00c3, 0x00c3, 0x00e7, 0x007e, 0x003c},
    {0x0018, 0x0038, 0x0078, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018,
        0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x003c},
    {0x001c, 0x003e, 0x00e7, 0x00c3, 0x0083, 0x0003, 0x0003, 0x0003,
        0x0006, 0x000c, 0x001c, 0x0030, 0x0070, 0x00e0, 0x00ff, 0x00ff},
    {0x003c, 0x007e, 0x00e7, 0x00c3, 0x0003, 0x0003, 0x0006, 0x001c,
        0x001c, 0x0006, 0x0003, 0x0003, 0x00c3, 0x00e7, 0x007e, 0x003c},
    {0x000e, 0x001e, 0x001e, 0x0036, 0x0066, 0x0066, 0x00c6, 0x00ff,
        0x00ff, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x000f},
    {0x00ff, 0x00ff, 0x00c0, 0x00c0, 0x00c0, 0x00c0, 0x00fc, 0x00fe,
        0x0087, 0x0003, 0x0003, 0x0003, 0x0003, 0x00c6, 0x00fe, 0x0078},
    {0x003c, 0x007e, 0x00e7, 0x00c3, 0x00c0, 0x00c0, 0x00c0, 0x00fc,
        0x00fe, 0x00e7, 0x00c3, 0x00c3, 0x00c3, 0x00e7, 0x007e, 0x003c},
    {0x00ff, 0x00ff, 0x0083, 0x0003, 0x0006, 0x0006, 0x000c, 0x000c,
        0x0018, 0x0018, 0x0030, 0x0030, 0x0060, 0x0060, 0x00c0, 0x00c0},
    {0x003c, 0x007e, 0x00e7, 0x00c3, 0x00c3, 0x00c3, 0x0066, 0x003c,
        0x003c, 0x0066, 0x00c3, 0x00c3, 0x00c3, 0x00e7, 0x007e, 0x003c},
    {0x003c, 0x007e, 0x00c7, 0x00c3, 0x00c3, 0x00c3, 0x00e7, 0x007f,
        0x003b, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

// Whether the rate is taken over the last frames, not over one.
// GLOBAL: KNIGHTRIDER 0x00637f14
bool g_unk0x00637f14 = true;

const int c_blank = 10; // the picture of an empty digit

class CUnkApplicationPart {
public:
    CUnkApplicationPart();

    void Unk0x0047ffe0(bool p_on, int p_bucketCount);
    void Unk0x004803c0(); // places the corners
    void Unk0x00480610();
    void Unk0x00480840();
    void Unk0x00480b90();

    CUnkRatePoint m_corners[3][4];                  // 0x00
    CUnkRatePointer<NiScreenPolygon> m_quads[3];    // 0x90
    CUnkRatePointer<CUnkRateProperty> m_digits[11]; // 0x9c
    CUnkRatePointer<CUnkRateProperty> m_alpha;      // 0xc8
    CUnkRatePointer<CUnkRateProperty> m_colouring;  // 0xcc
    CUnkRatePointer<CUnkRateProperty> m_depth;      // 0xd0
    bool m_on;                                      // 0xd4
    int m_rate;                                     // 0xd8
    int m_frames;                                   // 0xdc
    double m_sum;                                   // 0xe0
    double m_sumOfSquares;                          // 0xe8
    bool m_first;                                   // 0xf0
    double m_start;                                 // 0xf8
    double m_last;                                  // 0x100
    double m_times[20];                             // 0x108
    int m_index;                                    // 0x1a8
    double m_shortest;                              // 0x1b0
    double m_longest;                               // 0x1b8
    int m_bucketCount;                              // 0x1c0
    int* m_buckets;                                 // 0x1c4
    float m_left;                                   // 0x1c8
    float m_top;                                    // 0x1cc
    float m_width;                                  // 0x1d0
    float m_height;                                 // 0x1d4
    float m_space;                                  // 0x1d8
    CUnkRateColour m_colour;                        // 0x1dc
};

// FUNCTION: KNIGHTRIDER 0x0047fcc0
CUnkApplicationPart::CUnkApplicationPart()
{
    int i;
    for (i = 0; i < 11; i++) {
        m_digits[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        m_quads[i] = 0;
    }
    m_on = false;
    m_alpha = 0;
    m_colouring.SetByCall(0);
    m_frames = 0;
    m_sum = 0.0;
    m_sumOfSquares = 0.0;
    m_first = true;
    m_start = 0.0;
    m_last = 0.0;
    m_index = 0;
    m_rate = 0;
    m_bucketCount = 0;
    m_buckets = 0;
    // That the colour comes this late was found by searching.
    m_colour = CUnkRateColour(1.0f, 1.0f, 1.0f, 1.0f);
    m_left = 0.9f;
    m_top = 0.935f;
    m_width = 0.025f;
    m_height = 0.05f;
    m_space = 0.005f;
}

// Starts again, with or without the digits on the screen. With a number of buckets it also counts how often each rate
// occurs.
// FUNCTION: KNIGHTRIDER 0x0047ffe0
void CUnkApplicationPart::Unk0x0047ffe0(bool p_on, int p_bucketCount)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (m_quads[i]) {
            m_quads[i]->m_look->Clear();
        }
        m_quads[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        m_digits[i] = 0;
    }
    m_alpha = 0;
    m_colouring = 0;
    m_depth = 0;
    if (m_buckets) {
        delete[] m_buckets;
    }
    m_buckets = 0;
    if (p_on) {
        Unk0x00480610();
        Unk0x004803c0();
        Unk0x00480840();
    }
    m_bucketCount = p_bucketCount;
    if (p_bucketCount) {
        m_buckets = new int[p_bucketCount];
        if (!m_buckets) {
            m_bucketCount = 0;
        }
        else {
            memset(m_buckets, 0, m_bucketCount * sizeof(int));
        }
    }
    m_on = p_on;
    m_frames = 0;
    m_sum = 0.0;
    m_sumOfSquares = 0.0;
    m_first = true;
    m_start = 0.0;
    m_last = 0.0;
    m_index = 0;
    m_rate = 0;
    m_shortest = 100000.0;
    m_longest = -100000.0;
}

struct CUnkRateCorner : public CUnkRatePoint {
    CUnkRateCorner(float p_x, float p_y)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = 0.0f;
    }
};

// Places the corners of the three quads next to each other. The last digit, quad 0, is on the right.
// FUNCTION: KNIGHTRIDER 0x004803c0
void CUnkApplicationPart::Unk0x004803c0()
{
    float left = m_left;
    m_corners[2][0] = CUnkRateCorner(left, m_top);
    m_corners[2][1] = CUnkRateCorner(left + m_width, m_top);
    m_corners[2][2] = CUnkRateCorner(left + m_width, m_top + m_height);
    m_corners[2][3] = CUnkRateCorner(left, m_top + m_height);
    left += m_width + m_space;
    m_corners[1][0] = CUnkRateCorner(left, m_top);
    m_corners[1][1] = CUnkRateCorner(left + m_width, m_top);
    m_corners[1][2] = CUnkRateCorner(left + m_width, m_top + m_height);
    m_corners[1][3] = CUnkRateCorner(left, m_top + m_height);
    left += m_width + m_space;
    m_corners[0][0] = CUnkRateCorner(left, m_top);
    m_corners[0][1] = CUnkRateCorner(left + m_width, m_top);
    m_corners[0][2] = CUnkRateCorner(left + m_width, m_top + m_height);
    m_corners[0][3] = CUnkRateCorner(left, m_top + m_height);
}

// Makes the pictures of the digits and the properties that the quads share.
// FUNCTION: KNIGHTRIDER 0x00480610
void CUnkApplicationPart::Unk0x00480610()
{
    for (int i = 0; i < 11; i++) {
        CUnkPixelData* pixels = Unk0x004802e0(g_unk0x00637db4[i], 8);
        CUnkRateTexture* texture = 0;
        if (pixels) {
            texture = new CUnkRateTexture(pixels);
            texture->m_maps[0]->m_clamp = 0;
        }
        m_digits[i].SetByCall(reinterpret_cast<CUnkRateProperty*>(texture));
    }
    m_alpha.SetByCall(reinterpret_cast<CUnkRateProperty*>(new NiAlphaProperty));
    if (m_alpha) {
        SetFlag(m_alpha, true, 0);
        SetField(m_alpha, 6, 0xf, 1);
        SetField(m_alpha, 7, 0xf, 5);
    }
    m_colouring.SetByCall(reinterpret_cast<CUnkRateProperty*>(new CUnkPropertyB));
    if (m_colouring) {
        m_colouring->m_unk0x18 = 1;
        m_colouring->m_unk0x1c = 0;
    }
    m_depth = reinterpret_cast<CUnkRateProperty*>(new CUnkPropertyA);
    if (m_depth) {
        m_depth->m_flags &= ~1;
    }
}

// Makes the three quads, with the empty picture on each.
// FUNCTION: KNIGHTRIDER 0x00480840
void CUnkApplicationPart::Unk0x00480840()
{
    CUnkRateColour colours[4];
    int i;
    for (i = 0; i < 4; i++) {
        colours[i] = m_colour;
    }
    for (i = 0; i < 3; i++) {
        NiScreenPolygon* quad = new NiScreenPolygon(4, reinterpret_cast<const CUnkTriple3*>(m_corners[i]),
            reinterpret_cast<const CUnkPicturePlace*>(g_unk0x0065a4f0), reinterpret_cast<const CUnkVector4*>(colours));
        if (quad) {
            quad->m_look->Clear();
            quad->m_look->SetTexture(m_digits[c_blank]);
            quad->m_look->SetByCall(m_alpha);
            quad->m_look->Set(m_colouring);
            quad->m_look->Set(m_depth);
            m_quads[i] = quad;
        }
    }
}

// Puts the digits of the rate on the quads, the last digit first. Zeros in front are left empty.
// FUNCTION: KNIGHTRIDER 0x00480b90
void CUnkApplicationPart::Unk0x00480b90()
{
    bool empty[3];
    empty[0] = false;
    empty[1] = false;
    empty[2] = false;
    if (m_on) {
        int digits[3];
        int rate = m_rate;
        int i;
        for (i = 0; i < 3; i++) {
            digits[i] = rate % 10;
            rate /= 10;
        }
        for (i = 2; i >= 0 && digits[i] == 0; i--) {
            empty[i] = true;
        }
        for (i = 0; i < 3; i++) {
            if (m_quads[i]) {
                m_quads[i]->m_look->Clear();
                if (empty[i]) {
                    m_quads[i]->m_look->SetTexture(m_digits[c_blank]);
                }
                else {
                    m_quads[i]->m_look->SetTexture(m_digits[digits[i]]);
                }
                m_quads[i]->m_look->SetByCall(m_alpha);
                m_quads[i]->m_look->Set(m_colouring);
                m_quads[i]->m_look->Set(m_depth);
            }
        }
    }
}
