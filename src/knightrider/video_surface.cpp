// A step of the video player. CDaviVideoPlayerPC is the game's name (from its RTTI), the others are ours. The
// interfaces are DirectDraw's, as far as used here.

struct CUnkRect {
    int m_sides[4];
};

struct CUnkInterfaceId {
    unsigned int m_words[4];
};

struct CUnkSurface {
    virtual long __stdcall QueryInterface(const CUnkInterfaceId& p_id, void** p_found) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall Blt(CUnkRect* p_to, CUnkSurface* p_from, CUnkRect* p_part, unsigned long p_flags,
        void* p_effects) = 0; // vtable+0x14
};

struct CUnkVideoSample {
    virtual long __stdcall V00() = 0;
    virtual long __stdcall V04() = 0;
    virtual long __stdcall V08() = 0;
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall V14() = 0;
    virtual long __stdcall V18() = 0;
    virtual long __stdcall V1c() = 0;
    virtual long __stdcall GetSurface(CUnkSurface** p_surface, CUnkRect* p_part) = 0; // vtable+0x20
};

struct CUnkTextureType {
    const char* m_name;             // 0x00
    const CUnkTextureType* m_base; // 0x04
};

class CUnkPixelTexture {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkTextureType* GetType() const;
    CUnkSurface* Unk0x005c27a0();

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

// The type of a texture with a DirectDraw surface (LIKELY: surface_pixel.cpp reads a pixel of the same object).
// GLOBAL: KNIGHTRIDER 0x0065d358
int g_unk0x0065d358;

// The number of the interface IDirectDrawSurface, by its value (6C14DB81-A733-11CE-A521-0020AF0BE560).
// GLOBAL: KNIGHTRIDER 0x0061b2a0
extern const CUnkInterfaceId g_unk0x0061b2a0 = {{0x6c14db81, 0x11cea733, 0x200021a5, 0x60e50baf}};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005c27a0
// CUnkPixelTexture::Unk0x005c27a0

CUnkSurface* CUnkPixelTexture::Unk0x005c27a0()
{
    return 0;
}
#pragma auto_inline(on)

class CDaviVideoPlayerPC {
public:
    virtual void Unk0x004e2880(CUnkPixelTexture* p_texture);

    char m_unk0x04[0x20 - 0x04];
    CUnkVideoSample* m_sample; // 0x20
};

inline CUnkPixelTexture* AsTexture(CUnkPixelTexture* p_texture)
{
    return p_texture ? (p_texture->IsType(&g_unk0x0065d358) ? p_texture : 0) : 0;
}

// Copies the picture of the video to a texture.
// FUNCTION: KNIGHTRIDER 0x004e2880
void CDaviVideoPlayerPC::Unk0x004e2880(CUnkPixelTexture* p_texture)
{
    CUnkSurface* surface;
    AsTexture(p_texture)->Unk0x005c27a0()->QueryInterface(g_unk0x0061b2a0, reinterpret_cast<void**>(&surface));
    CUnkSurface* picture = 0;
    CUnkRect part;
    m_sample->GetSurface(&picture, &part);
    surface->Blt(&part, picture, &part, 0x1000000, 0);
    surface->Release();
}
