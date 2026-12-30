// Opening the sound of a named stream. All names are ours.

#include "davi_string.h"

#include <string.h>

extern void(__stdcall* g_unk0x006adec0)(void*);

typedef int(__stdcall* CUnkSoundOpen)(const char* p_name, int p_flags);
typedef int(__stdcall* CUnkSoundHandle)(const char* p_name);
typedef void(__stdcall* CUnkSoundConvert)(int p_first, int p_second, const char* p_name, int* p_third,
                                          int* p_fourth, int p_flags);
typedef void(__stdcall* CUnkSoundClose)(int p_handle);

struct CUnkStreamInfo {
    int m_unk0x00[3];
    int m_values[3]; // 0x0c
    int m_unk0x18[3];
};

typedef void(__stdcall* CUnkSoundQuery)(int p_handle, CUnkStreamInfo* p_info);

#define SOUND_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

class CUnkNamedStream {
public:
    void Unk0x004d8ea0();

    char m_unk0x00[0x08];
    int m_first;         // 0x08
    DaviString m_name;   // 0x0c
    DaviString m_format; // 0x10
    int m_unk0x14;
    int m_second;    // 0x18
    int m_values[3]; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d8ea0
void CUnkNamedStream::Unk0x004d8ea0()
{
    m_first = SOUND_CALL(CUnkSoundOpen)(m_name.Text(), 0);
    m_second = SOUND_CALL(CUnkSoundHandle)(m_name.Text());
    if (_strcmpi(m_format.Text(), ".mp3") == 0) {
        int first;
        int second;
        SOUND_CALL(CUnkSoundConvert)(m_first, m_second, m_format.Text(), &first, &second, 0);
        SOUND_CALL(CUnkSoundClose)(m_first);
        m_first = first;
        m_second = second;
    }
    CUnkStreamInfo info;
    SOUND_CALL(CUnkSoundQuery)(m_first, &info);
    m_values[0] = info.m_values[0];
    m_values[1] = info.m_values[1];
    m_values[2] = info.m_values[2];
}
