// Reading one byte of a texture's surface. All names are ours; the surface is a DirectDraw one.

#include <string.h>

struct CUnkSurfaceDesc {
    unsigned long m_size;  // 0x00
    char m_unk0x04[0x0c];
    long m_pitch;          // 0x10
    char m_unk0x14[0x10];
    unsigned char* m_bits; // 0x24
    char m_unk0x28[0x7c - 0x28];
};

struct CUnkSurface {
    virtual long __stdcall V00();
    virtual long __stdcall V04();
    virtual long __stdcall V08();
    virtual long __stdcall V0c();
    virtual long __stdcall V10();
    virtual long __stdcall V14();
    virtual long __stdcall V18();
    virtual long __stdcall V1c();
    virtual long __stdcall V20();
    virtual long __stdcall V24();
    virtual long __stdcall V28();
    virtual long __stdcall V2c();
    virtual long __stdcall V30();
    virtual long __stdcall V34();
    virtual long __stdcall V38();
    virtual long __stdcall V3c();
    virtual long __stdcall V40();
    virtual long __stdcall V44();
    virtual long __stdcall V48();
    virtual long __stdcall V4c();
    virtual long __stdcall V50();
    virtual long __stdcall V54();
    virtual long __stdcall V58();
    virtual long __stdcall V5c();
    virtual long __stdcall V60();
    virtual long __stdcall Lock(void* p_rect, CUnkSurfaceDesc* p_desc, unsigned long p_flags, void* p_event); // 0x64
    virtual long __stdcall V68();
    virtual long __stdcall V6c();
    virtual long __stdcall V70();
    virtual long __stdcall V74();
    virtual long __stdcall V78();
    virtual long __stdcall V7c();
    virtual long __stdcall Unlock(void* p_rect); // 0x80
};

class CUnkPixelTexture {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58();
    virtual unsigned int Unk0x5c(); // 0x5c: the bits of a pixel

    CUnkSurface* Unk0x005c27a0();
};

// FUNCTION: KNIGHTRIDER 0x00606ca0
int Unk0x00606ca0(CUnkPixelTexture* p_texture, int p_x, int p_y)
{
    CUnkSurface* surface = p_texture->Unk0x005c27a0();
    CUnkSurfaceDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.m_size = sizeof(desc);
    if (surface->Lock(0, &desc, 0x11, 0)) {
        return 0;
    }
    unsigned int bits = p_texture->Unk0x5c();
    bits *= p_x;
    unsigned char* row = desc.m_bits + desc.m_pitch * p_y;
    int value = row[bits >> 3];
    surface->Unlock(0);
    return value;
}
