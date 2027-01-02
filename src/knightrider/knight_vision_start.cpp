// How the night view of KITT gets its settings, the noise that it lays over the picture and the properties of that noise.
// CAppCameraPropertyStaticKnightVision and the names that start with Ni are the game's (from its RTTI), LIKELY
// NiScreenPolygon (see screen_polygon_item.cpp). CUnkPropertyA is its NiZBufferProperty (vtable 0x0060e468) and
// CUnkPropertyB its NiVertexColorProperty (vtable 0x0060e4d8). The names of the settings are the game's too; the other
// names are ours.

#include <stdlib.h>

#include "davi_memory.h"
#include "hud_parts.h"

// LIKELY the runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

struct CUnkTriple3 {
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkPicturePlace {
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkVector4 {
    CUnkVector4(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}

    float m_x; // 0x00: red
    float m_y; // 0x04: green
    float m_z; // 0x08: blue
    float m_w; // 0x0c: how much of it is seen
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// A counted object that is released without marking it.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer whose release is a call.
template <class T>
class CUnkMemberPtr {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            reinterpret_cast<CUnkPlainCounted*>(p_object)->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

// The same, with the release in place. Which of the two goes where was read from the calls.
template <class T>
class CUnkPlacePtr {
public:
    void operator=(T* p_object)
    {
        if (p_object) {
            reinterpret_cast<CUnkPlainCounted*>(p_object)->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkPlainCounted*>(m_object)->Release();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int Kind(); // vtable+0x2c

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

struct CUnkInPlaceTag {};

// The same constructor twice: the original calls it for three of the properties and has it in place for the last two.
class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    NiProperty(CUnkInPlaceTag) : m_flags(0) {}
    virtual ~NiProperty();

    unsigned short m_flags; // 0x14
};

class CUnkPropertyA : public NiProperty {
public:
    CUnkPropertyA() : NiProperty(CUnkInPlaceTag())
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
    void ClearBoth() { m_flags &= ~3; }

    int m_unk0x18; // 0x18
};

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

// As in particle_blend_properties.cpp, which explains the two factors and has the table.
enum BlendFactor {
    BlendFactor_SourceColor = 2,
    BlendFactor_DestinationColor = 4,
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty() { Start(); }
    NiAlphaProperty(CUnkInPlaceTag p_tag) : NiProperty(p_tag) { Start(); }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // See corona_construction.cpp for why this is here.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    __forceinline void Start()
    {
        SetBit(false, 0);
        SetField(BlendFactor_SourceAlpha, 0xf, 1);
        SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }
    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }
    void SetBlending() { m_flags |= 1; }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class CUnkNoisePicture {
public:
    virtual ~CUnkNoisePicture();

    int m_refs; // 0x04
    char m_unk0x08[0x3c - 0x08];
    bool m_unk0x3c; // 0x3c: of a NiSourceTexture
};

// One map of the texturing property; ni_texturing_property.h says more of the name.
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    CUnk0x00517f80 m_texture; // 0x04
    int m_unk0x08;            // 0x08
    int m_unk0x0c;            // 0x0c
    int m_unk0x10;            // 0x10
    short m_unk0x14;          // 0x14
    short m_unk0x16;          // 0x16
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14
};

class CUnkPictureSlots : public CUnkSlotArray<int> {
public:
    NiTexturingProperty* At(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_base[p_index]);
    }
    void Put(unsigned int p_index, NiTexturingProperty* const& p_picture)
    {
        SetAt(p_index, reinterpret_cast<const int&>(p_picture));
    }
};

// The texturing property itself, LIKELY the program's own NiTexturingProperty.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty(); // 0x0059f4d0, the engine's
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    __forceinline NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.At(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.Put(0, map);
        }
        return map;
    }
    void SetClamping(int p_mode) { Map()->m_unk0x0c = p_mode; }
    void SetPicture(CUnkNoisePicture* p_picture)
    {
        Map()->m_texture.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_picture));
    }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

struct CUnkPixelFormat;
extern CUnkPixelFormat g_unk0x0065cd08; // bit_picture.cpp

class CUnkPixelData {
public:
    CUnkPixelData(unsigned int p_width, unsigned int p_height, const CUnkPixelFormat& p_format,
                  unsigned int p_levels); // 0x0058da50

    unsigned char* Pixels(unsigned int p_level) const
    {
        if (!(p_level < m_levels)) {
            Unk0x00557ae7("uiMipmapLevel < m_uiMipmapLevels",
                "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiPixelData.inl", 0x4f);
        }
        return m_pixels + m_offsets[p_level];
    }
    void Changed() { m_revision++; }

    char m_unk0x00[0x2c];
    unsigned char* m_pixels;  // 0x2c
    char m_unk0x30[0x38 - 0x30];
    unsigned int* m_offsets;  // 0x38
    unsigned int m_levels;    // 0x3c
    int m_unk0x40;            // 0x40
    unsigned int m_revision;  // 0x44
};

// What kind of picture is asked for. The meaning of the numbers is not known.
struct CUnkPictureWish {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

CUnkPicture* Unk0x00596f80(CUnkPixelData* p_pixels, const CUnkPictureWish* p_wish); // shadow_map_construction.cpp

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Put(CUnkNiBase* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    struct Place : public CUnk0x00517f80 {
        CUnkNiBase* m_object;
    } m_items[1]; // 0x08
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    void Changed(unsigned short p_what) { m_flags |= p_what; }

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_flags; // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

class NiNode;

// The program folded the functions of the counted pointers; the constructor has its name in leaf_getters_100c.cpp, the
// destructor in target_settings.cpp.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    __forceinline ~CDaviRCPtr();

    void* m_object; // 0x00
};

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(NiScreenPolygon* p_part) : m_object(p_part)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkHullPartPtr();                             // target_settings.cpp
    void operator=(const CUnkHullPartPtr& p_other); // target_settings.cpp

    bool operator==(const CUnkHullPartPtr& p_other) const { return m_object == p_other.m_object; }
    bool operator==(const CDaviRCPtr<NiNode>& p_other) const { return m_object == p_other.m_object; }

    NiScreenPolygon* m_object; // 0x00
};

inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    reinterpret_cast<CUnkHullPartPtr*>(this)->~CUnkHullPartPtr();
}

// The same, for a place on the stack; its release is another function.
struct CUnkThingRef {
    CUnkThingRef(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkThingRef()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    NiScreenPolygon* m_object; // 0x00
};

class CUnkPartArray {
public:
    virtual ~CUnkPartArray();

    unsigned int Unk0x0043bae0(unsigned int p_index, const CUnkHullPartPtr& p_part); // part_array_growing.cpp
    __forceinline void Add(const CUnkHullPartPtr& p_part)
    {
        if (p_part == CUnkHullPartPtr(0)) {
            return;
        }
        for (unsigned int i = 0; i < m_size; i++) {
            if (m_parts[i] == CDaviRCPtr<NiNode>(0)) {
                m_parts[i] = p_part;
                m_used++;
                return;
            }
        }
        Unk0x0043bae0(m_size, p_part);
    }

    CUnkHullPartPtr* m_parts; // 0x04
    unsigned int m_capacity;  // 0x08
    unsigned int m_size;      // 0x0c
    unsigned int m_used;      // 0x10
    unsigned int m_growBy;    // 0x14
};

// The engine's camera.
class CUnkViewCamera {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        m_polygons.Add(reinterpret_cast<const CUnkHullPartPtr&>(CUnkThingRef(p_polygon)));
        p_polygon->Changed(1);
    }

    char m_unk0x00[0x180];
    CUnkPartArray m_polygons; // 0x180
    char m_unk0x198[0x1b0 - 0x198];
    CUnkPlacePtr<CUnkHudRenderer> m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

// camera_static_constructors.cpp has the constructor and the table, camera_overlay_updates.cpp uses the members.
class CAppCameraPropertyStaticKnightVision : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticKnightVision();
    virtual ~CAppCameraPropertyStaticKnightVision();

    void Unk0x00404da0(const CUnkStepInfo* p_info);

    int m_unk0x0c;
    CUnkMemberPtr<NiAlphaProperty> m_blending;    // 0x10: of the noise
    CUnkPlacePtr<NiAlphaProperty> m_unk0x14;      // 0x14
    CUnkMemberPtr<CUnkPictureProperty> m_picture; // 0x18
    CUnkMemberPtr<CUnkPropertyB> m_shading;       // 0x1c
    CUnkPlacePtr<CUnkViewCamera> m_camera;        // 0x20
    CUnkMemberPtr<NiScreenPolygon> m_noise;       // 0x24
    CUnkMemberPtr<CUnkNoisePicture> m_texture;    // 0x28
    CUnkMemberPtr<CUnkPixelData> m_pixels;        // 0x2c
    int m_passes;                                 // 0x30
    float m_width;                                // 0x34
    float m_height;                               // 0x38
};

#define KNIGHT_VISION(name, value)                                                                                     \
    reinterpret_cast<CUnk0x00483ec0*>(p_info->Application())                                                           \
        ->Unk0x00483ec0()                                                                                              \
        ->Unk0x004dc210("KnightVision")                                                                                \
        ->Unk0x004dca10(name, value)                                                                                   \
        ->Unk0x004dd850()

// Reads the section "KnightVision". If the noise is not there yet, it makes a polygon as large as the screen, in the colour
// of the settings, and a picture of 64 by 64 points for it, each of a random light grey. The picture is laid over the
// screen so many times that one point of it covers TileFactor points of the screen. Then a camera of its own gets the
// polygon.
// FUNCTION: KNIGHTRIDER 0x00404da0
void CAppCameraPropertyStaticKnightVision::Unk0x00404da0(const CUnkStepInfo* p_info)
{
    float red = KNIGHT_VISION("R", "0.0").ToFloat();
    float green = KNIGHT_VISION("G", "1.0").ToFloat();
    float blue = KNIGHT_VISION("B", "0.0").ToFloat();
    float factor = KNIGHT_VISION("TileFactor", "0.5").ToFloat();
    m_passes = KNIGHT_VISION("MultiPassCount", "2").ToInt();
    if (!m_noise.Get()) {
        CUnkTriple3 places[4] = {CUnkTriple3(0.0f, 0.0f, 0.0f), CUnkTriple3(1.0f, 0.0f, 0.0f),
            CUnkTriple3(1.0f, 1.0f, 0.0f), CUnkTriple3(0.0f, 1.0f, 0.0f)};
        int width = p_info->Application()->m_renderer->Width();
        int height = p_info->Application()->m_renderer->Height();
        m_width = width * factor / 64.0f;
        m_height = height * factor / 64.0f;
        CUnkPicturePlace pictures[4] = {CUnkPicturePlace(0.0f, 0.0f), CUnkPicturePlace(m_width, 0.0f),
            CUnkPicturePlace(m_width, m_height), CUnkPicturePlace(0.0f, m_height)};
        CUnkVector4 colors[4] = {CUnkVector4(red, green, blue, 1.0f), CUnkVector4(red, green, blue, 1.0f),
            CUnkVector4(red, green, blue, 1.0f), CUnkVector4(red, green, blue, 1.0f)};
        m_noise = new NiScreenPolygon(4, places, pictures, colors);

        m_pixels = new CUnkPixelData(64, 64, g_unk0x0065cd08, 1);
        CUnkPictureWish wish;
        wish.m_unk0x08 = 3;
        wish.m_unk0x00 = 2;
        wish.m_unk0x04 = 0;
        m_texture = reinterpret_cast<CUnkNoisePicture*>(Unk0x00596f80(m_pixels.Get(), &wish));
        m_texture->m_unk0x3c = false;

        m_picture = new CUnkPictureProperty;
        m_picture->m_mode = 2;
        m_picture->SetClamping(0);
        m_picture->SetPicture(m_texture.Get());

        unsigned char* pixel = m_pixels->Pixels(0);
        for (int i = 0; i < 64 * 64; i++) {
            unsigned char light = (unsigned char) (rand() * (55.0f / 32767));
            light = (unsigned char) (light + 200.0f);
            *pixel++ = light;
            *pixel++ = light;
            *pixel++ = light;
            *pixel++ = 255;
        }
        m_pixels->Changed();

        m_shading = new CUnkPropertyB;
        m_shading->m_unk0x18 = 1;
        m_shading->m_unk0x1c = 0;
        m_noise->m_properties->Put(m_shading.Get());

        m_blending = new NiAlphaProperty;
        m_blending->SetBit(true, 0);
        m_blending->SetSource(BlendFactor_DestinationColor);
        m_blending->SetTarget(BlendFactor_SourceColor);
        m_noise->m_properties->Put(m_blending.Get());

        m_unk0x14 = new NiAlphaProperty(CUnkInPlaceTag());
        m_unk0x14->SetBlending();
        m_unk0x14->SetSource(BlendFactor_SourceColor);
        m_unk0x14->SetTarget(BlendFactor_DestinationColor);

        CUnkPropertyA* depth = new CUnkPropertyA;
        depth->ClearBoth();
        m_noise->m_properties->Put(depth);
    }
    if (!m_camera.Get()) {
        m_camera = new CUnkViewCamera;
        m_camera->m_renderer = p_info->Application()->m_renderer;
    }
    m_camera->AddPolygon(m_noise.Get());
}