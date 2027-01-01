// Loads a sound that plays in the world. CSoundDef and CSoundDef3d are the game's names (from its RTTI), the others are
// ours. All calls of the sound library go through one pointer in the program, so which function each of them is, is only
// LIKELY: it follows from the arguments.

#include "davi_rc.h"
#include "davi_string.h"

#include <string.h>

extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
#define SOUND_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

typedef void*(__stdcall* CUnkReadFile)(const char* p_name, void* p_where);
typedef int(__stdcall* CUnkFileSize)(const char* p_name);

// What the library says about a sound.
struct CUnkSoundInfo {
    int m_format;
    const void* m_data;
    int m_dataSize;
    int m_rate; // 0x0c
    int m_bits; // 0x10
    int m_channels;
    char m_unk0x18[0x78 - 0x18];
};

typedef int(__stdcall* CUnkUnpack)(void* p_file, int p_size, const char* p_kind, void** p_sound, int* p_soundSize,
    void* p_progress);
typedef int(__stdcall* CUnkDescribe)(void* p_sound, CUnkSoundInfo* p_info);
typedef int(__stdcall* CUnkConvertedSize)(int p_rate, int p_format, int p_count, CUnkSoundInfo* p_info);
typedef void*(__stdcall* CUnkTakeMemory)(int p_size);
typedef int(__stdcall* CUnkConvert)(void* p_to, int p_size, int p_rate, int p_format, int p_count, CUnkSoundInfo* p_info);

struct CUnkSoundBank {
    char m_unk0x00[0x10];
    int m_rate; // 0x10
    int m_bits; // 0x14
    char m_unk0x18[0x2ac - 0x18];
    bool m_unk0x2ac; // while it is off, a sound keeps its own rate and bits
};

CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp
bool Unk0x00432a30();           // hundred_byte_methods.cpp
int Unk0x004d9250(int p_kind, int p_value); // tiny_methods2.cpp: the format for a number of channels and bits

class CSoundDef : public CDaviObjectVirtual {
public:
    virtual ~CSoundDef();

    int m_unk0x04;
    void* m_sound;     // 0x08
    DaviString m_name; // 0x0c
    DaviString m_kind; // 0x10: the ending of the name of the file
    int m_unk0x14;
};

class CSoundDef3d : public CSoundDef {
public:
    virtual ~CSoundDef3d();
    virtual void Unk0x04();

    void Unk0x004d90b0();

    int m_size;     // 0x18
    int m_rate;     // 0x1c
    int m_bits;     // 0x20
    int m_channels; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004d90b0
void CSoundDef3d::Unk0x004d90b0()
{
    void* file = SOUND_CALL(CUnkReadFile)(m_name.Text(), 0);
    int fileSize = SOUND_CALL(CUnkFileSize)(m_name.Text());
    void* wave;
    if (!_strcmpi(m_kind.Text(), ".mp3")) {
        int waveSize;
        SOUND_CALL(CUnkUnpack)(file, fileSize, m_kind.Text(), &wave, &waveSize, 0);
        g_unk0x006adec0(file);
    }
    else {
        wave = file;
    }
    CUnkSoundInfo info;
    SOUND_CALL(CUnkDescribe)(wave, &info);
    CUnkSoundBank* bank = Unk0x004d6cc0();
    int rate = bank->m_rate;
    int bits = bank->m_bits;
    if (!Unk0x004d6cc0()->m_unk0x2ac) {
        rate = info.m_rate;
        bits = info.m_bits;
        if (bits < 8) {
            bits = 8;
        }
    }
    if (Unk0x00432a30() && bits > 8) {
        bits = 8;
    }
    if (Unk0x00432a30() && rate > 11025) {
        rate = 11025;
    }
    int format = Unk0x004d9250(1, bits);
    int size = SOUND_CALL(CUnkConvertedSize)(rate, format, 1, &info);
    void* sound = SOUND_CALL(CUnkTakeMemory)(size);
    size = SOUND_CALL(CUnkConvert)(sound, size, rate, format, 1, &info);
    g_unk0x006adec0(wave);
    m_sound = sound;
    m_size = size;
    m_rate = rate;
    m_bits = bits;
    m_channels = 1;
}
