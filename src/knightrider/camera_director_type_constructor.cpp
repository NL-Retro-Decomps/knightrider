// The constructor of the type of the director of a cinematic, which makes the picture that the film is drawn on. The
// class name is the game's (from its RTTI), all other names are ours. The interfaces are DirectDraw's and Direct3D's,
// as far as used here.

#include "object_types.h"

struct CUnkSurfaceCaps {
    unsigned int m_unk0x00 : 14;
    unsigned int m_videoMemory : 1;
    unsigned int m_unk0x0f : 17;
    unsigned int m_unk0x04[3];
};

struct CUnkSurface {
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1c() = 0;
    virtual long __stdcall V20() = 0;
    virtual long __stdcall V24() = 0;
    virtual long __stdcall V28() = 0;
    virtual long __stdcall V2c() = 0;
    virtual long __stdcall V30() = 0;
    virtual long __stdcall V34() = 0;
    virtual long __stdcall GetCaps(CUnkSurfaceCaps* p_caps) = 0; // vtable+0x38
};

struct CUnkDeviceCaps {
    char m_unk0x00[0xba];
    unsigned short m_texturesAtOnce; // 0xba
    char m_unk0xbc[0xec - 0xbc];
};

struct CUnkDevice {
    virtual long __stdcall V00() = 0;
    virtual long __stdcall V04() = 0;
    virtual long __stdcall V08() = 0;
    virtual long __stdcall GetCaps(CUnkDeviceCaps* p_caps) = 0; // vtable+0x0c
};

struct CUnkTextureType {
    const char* m_name;            // 0x00
    const CUnkTextureType* m_base; // 0x04
};

// The engine's object that draws with Direct3D (video_surface.cpp uses the same functions).
class CUnkPixelTexture {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkTextureType* GetType() const;
    CUnkSurface* Unk0x005c27a0();
    CUnkDevice* Unk0x005c27b0();

    bool IsType(const void* p_type) const
    {
        for (const CUnkTextureType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065d358; // video_surface.cpp

// The kind of picture that is asked for.
// GLOBAL: KNIGHTRIDER 0x0065d028
int g_unk0x0065d028;

struct CUnkPictureSurface {
    char m_unk0x00[0x10];
    CUnkSurface* m_surface; // 0x10
};

struct CUnkPictureData {
    char m_unk0x00[0x40];
    CUnkPictureSurface* m_unk0x40; // 0x40
};

// A picture that the engine can draw on.
class CUnkPicture {
public:
    virtual ~CUnkPicture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x20 - 0x08];
    CUnkPictureData* m_data; // 0x20
    bool m_unk0x24;          // 0x24
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00590a90
// Unk0x00590a90

CUnkPicture* Unk0x00590a90(int p_width, int p_height, CUnkPixelTexture* p_renderer, void* p_format)
{
    return 0;
}
#pragma auto_inline(on)

struct CUnkDetailChoice {
    char m_unk0x00[0x188];
    int m_detail; // 0x188
};

struct CUnkCinemaMaker {
    char m_unk0x00[0x0c];
    CUnkPixelTexture* m_renderer; // 0x0c
    char m_unk0x10[0x3ac - 0x10];
    CUnkDetailChoice* m_choice; // 0x3ac
};

// VTABLE: KNIGHTRIDER 0x0060ef64
class CDaviGameObjectCinematicDirectorType : public CDaviGameObjectType {
public:
    CDaviGameObjectCinematicDirectorType(CUnkCinemaMaker* p_maker);
    virtual ~CDaviGameObjectCinematicDirectorType();

    bool m_usable;                     // 0x34
    CDaviRCPtr<CUnkPicture> m_picture; // 0x38
    CUnkSurface* m_screen;             // 0x3c
    CUnkSurface* m_surface;            // 0x40
};

inline CUnkPixelTexture* AsRenderer(CUnkPixelTexture* p_renderer)
{
    if (!p_renderer) {
        return 0;
    }
    return p_renderer->IsType(&g_unk0x0065d358) ? p_renderer : 0;
}

// The picture is used only when it lies in the memory of the video card, as the screen does.
// FUNCTION: KNIGHTRIDER 0x0041fe70
CDaviGameObjectCinematicDirectorType::CDaviGameObjectCinematicDirectorType(CUnkCinemaMaker* p_maker)
    : CDaviGameObjectType("CinematicDirector"), m_usable(false), m_screen(0), m_surface(0)
{
    CUnkPixelTexture* base = p_maker->m_renderer;
    CUnkPixelTexture* renderer = AsRenderer(base);
    CUnkDeviceCaps device;
    renderer->Unk0x005c27b0()->GetCaps(&device);
    int detail = p_maker->m_choice->m_detail;
    if ((device.m_texturesAtOnce >= 2 && detail == 2) || detail == 3) {
        m_screen = renderer->Unk0x005c27a0();
        m_screen->AddRef();
        CUnkSurfaceCaps caps;
        m_screen->GetCaps(&caps);
        bool screenInVideo = caps.m_videoMemory;
        m_picture = Unk0x00590a90(0x80, 0x80, base, &g_unk0x0065d028);
        m_picture->m_unk0x24 = true;
        m_surface = m_picture->m_data->m_unk0x40->m_surface;
        m_surface->AddRef();
        m_surface->GetCaps(&caps);
        bool surfaceInVideo = caps.m_videoMemory;
        if (screenInVideo && surfaceInVideo) {
            m_usable = true;
        }
        else {
            m_picture = 0;
            m_screen->Release();
            m_surface->Release();
            m_usable = false;
        }
    }
    else {
        m_usable = false;
    }
}
