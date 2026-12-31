// Making a voice for a sound: the definition is looked up in its store, and kept by the voice. CSoundDef2d,
// CSoundDef3d, CSoundDefMusic, CVoice2d, CVoice3d and CVoiceMusic are the game's names (from its RTTI); names
// with Unk in them, the store and the functions are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "zeroed.h"

class CSoundDef2d : public CDaviRC {};
class CSoundDef3d : public CDaviRC {};
class CSoundDefMusic : public CDaviRC {};

// Defined in sorted_resources.cpp.
template <class T>
class CUnkResourceStore {
public:
    CDaviRCPtr<T> FindOrAdd(const DaviString& p_name, int p_unk);

    char m_unk0x00[0x18];
};

// What the voices share, as far as used here.
// its constructor is the function matched in leaf_getters_100c.cpp
class CVoice {
public:
    CVoice();
    virtual ~CVoice();

    int m_unk0x04;
    int m_unk0x08;
    char m_unk0x0c[0x10];
    int m_unk0x1c;
};

class CVoice2d : public CVoice {
public:
    CVoice2d(CDaviRCPtr<CSoundDef2d> p_definition, int p_unk);
    virtual ~CVoice2d();

    int m_unk0x20;
};

class CVoiceMusic : public CVoice2d {
public:
    CVoiceMusic(CDaviRCPtr<CSoundDefMusic> p_definition, int p_unk);
};

class CVoice3d : public CVoice {
public:
    CVoice3d(CDaviRCPtr<CSoundDef3d> p_definition, int p_unk);
    virtual ~CVoice3d();

    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    float m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    CUnkZeroed<int> m_unk0x48;
    CUnkZeroed<int> m_unk0x4c;
    float m_unk0x50;
    float m_unk0x54;
    float m_unk0x58;
    char m_unk0x5c[0xc];
};

class CVoiceManager {
public:
    CVoiceManager(); // leaf_methods_three.cpp

    char m_unk0x00[0x2c];
};

class CUnk0x004d87f0 {
public:
    CUnk0x004d87f0(); // small_families.cpp

    char m_unk0x00[0x18];
};

int __stdcall Unk0x004d6b10(int p_unk, void** p_made);                      // voice_controls.cpp
void __stdcall Unk0x004d6b30(int p_slot);                                   // small_passers.cpp
long __stdcall Unk0x004d6b40(int p_slot, long p_offset, int p_origin);      // sibling_shapes.cpp
int __stdcall Unk0x004d6b60(int p_slot, void* p_buffer, unsigned int p_count); // sibling_shapes.cpp

// The program's calls into the sound library go through this one slot.
extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
typedef void(__stdcall* CUnkFileCallbacks)(void* p_open, void* p_close, void* p_seek, void* p_read);

struct CUnkSoundBank {
    CUnkSoundBank();

    bool m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    bool m_unk0x0c;
    int m_rate;     // 0x10
    int m_bits;     // 0x14
    int m_channels; // 0x18
    int m_unk0x1c;
    DaviString m_names[64]; // 0x20
    char m_unk0x120[0x220 - 0x120];
    int m_unk0x220;
    int m_unk0x224;
    int m_unk0x228;
    int m_unk0x22c;
    int m_unk0x230;
    int m_unk0x234;
    float m_unk0x238;
    int m_unk0x23c;
    int m_unk0x240;
    int m_unk0x244;
    float m_unk0x248;
    int m_unk0x24c;
    int m_unk0x250;
    int m_unk0x254;
    int m_unk0x258;
    int m_unk0x25c;
    CUnkZeroed<int> m_unk0x260;
    CUnkZeroed<int> m_unk0x264;
    CVoiceManager m_voices;  // 0x268
    CUnk0x004d87f0 m_unk0x294; // 0x294: the store of one of the kinds
    bool m_unk0x2ac;
};

CUnkSoundBank* Unk0x004d6cc0();

class CUnkVoiceFactory {
public:
    CVoice2d* Unk0x004d76e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c, bool p_d);
    CVoiceMusic* Unk0x004d7760(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c, bool p_d);
    CVoice3d* Unk0x004d77e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c);
};

// FUNCTION: KNIGHTRIDER 0x004d76e0
CVoice2d* CUnkVoiceFactory::Unk0x004d76e0(const DaviString& p_name, int p_voice, int p_a, int p_b,
                                          int p_definition, bool p_c, bool p_d)
{
    CDaviRCPtr<CSoundDef2d> definition =
        reinterpret_cast<CUnkResourceStore<CSoundDef2d>*>(&Unk0x004d6cc0()->m_unk0x294)->FindOrAdd(p_name, p_definition);
    return new CVoice2d(definition, p_voice);
}

// FUNCTION: KNIGHTRIDER 0x004d7760
CVoiceMusic* CUnkVoiceFactory::Unk0x004d7760(const DaviString& p_name, int p_voice, int p_a, int p_b,
                                             int p_definition, bool p_c, bool p_d)
{
    CDaviRCPtr<CSoundDefMusic> definition =
        reinterpret_cast<CUnkResourceStore<CSoundDefMusic>*>(&Unk0x004d6cc0()->m_unk0x294)->FindOrAdd(p_name, p_definition);
    return new CVoiceMusic(definition, p_voice);
}

// FUNCTION: KNIGHTRIDER 0x004d77e0
CVoice3d* CUnkVoiceFactory::Unk0x004d77e0(const DaviString& p_name, int p_voice, int p_a, int p_b,
                                          int p_definition, bool p_c)
{
    CDaviRCPtr<CSoundDef3d> definition =
        reinterpret_cast<CUnkResourceStore<CSoundDef3d>*>(&Unk0x004d6cc0()->m_unk0x294)->FindOrAdd(p_name, p_definition);
    return new CVoice3d(definition, p_voice);
}

// Music is a voice without the third dimension: its definition is passed on as one of those.
// FUNCTION: KNIGHTRIDER 0x004d86e0
CVoiceMusic::CVoiceMusic(CDaviRCPtr<CSoundDefMusic> p_definition, int p_unk)
    : CVoice2d(*reinterpret_cast<const CDaviRCPtr<CSoundDef2d>*>(&p_definition), p_unk)
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d6b80
CUnkSoundBank::CUnkSoundBank()
    : m_unk0x00(false), m_unk0x04(1), m_unk0x08(0), m_unk0x0c(false), m_rate(22050), m_bits(8), m_channels(2),
      m_unk0x1c(0), m_unk0x220(0), m_unk0x224(0), m_unk0x228(0), m_unk0x22c(0), m_unk0x230(0), m_unk0x234(0),
      m_unk0x238(1.0f), m_unk0x23c(0), m_unk0x240(0), m_unk0x244(0), m_unk0x248(1.0f), m_unk0x24c(0),
      m_unk0x250(0), m_unk0x254(0), m_unk0x258(0), m_unk0x25c(0), m_unk0x2ac(true)
{
    reinterpret_cast<CUnkFileCallbacks>(g_unk0x006adec0)(reinterpret_cast<void*>(Unk0x004d6b10), reinterpret_cast<void*>(Unk0x004d6b30),
                                                         reinterpret_cast<void*>(Unk0x004d6b40),
                                                         reinterpret_cast<void*>(Unk0x004d6b60));
}

// GLOBAL: KNIGHTRIDER 0x0065b5fc
CUnkSoundBank* g_unk0x0065b5fc;

// FUNCTION: KNIGHTRIDER 0x004d6cc0
CUnkSoundBank* Unk0x004d6cc0()
{
    if (!g_unk0x0065b5fc) {
        g_unk0x0065b5fc = new CUnkSoundBank;
    }
    return g_unk0x0065b5fc;
}

// FUNCTION: KNIGHTRIDER 0x004d7f00
CVoice2d::CVoice2d(CDaviRCPtr<CSoundDef2d> p_definition, int p_unk)
{
    // the definition is kept where the base has its word at 0x04
    reinterpret_cast<CDaviRCPtr<CSoundDef2d>&>(m_unk0x04) = p_definition.Get();
    m_unk0x08 = p_unk;
    m_unk0x1c = 0;
}


// FUNCTION: KNIGHTRIDER 0x004d8110
CVoice3d::CVoice3d(CDaviRCPtr<CSoundDef3d> p_definition, int p_unk)
    : m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0), m_unk0x3c(1.0f), m_unk0x40(0), m_unk0x44(0)
{
    reinterpret_cast<CDaviRCPtr<CSoundDef3d>&>(m_unk0x04) = p_definition.Get();
    m_unk0x08 = p_unk;
    m_unk0x1c = 0;
    m_unk0x50 = 500.0f;
    m_unk0x54 = 1000.0f;
    m_unk0x58 = -1.0f;
}
#pragma auto_inline(on)
