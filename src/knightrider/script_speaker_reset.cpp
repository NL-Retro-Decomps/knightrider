// Stopping and forgetting all sounds of the scripts. CSndEngine is the game's name (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_string.h"

class IniEntry;

// The original does not put this array's Clear in place, so only its shape is given here (ini_file.cpp has it).
template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);

    IniEntry** m_items;
    int m_count;
    int m_capacity;
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkSoundBankShape {
    char m_unk0x00[0x1c];
    void** m_sounds; // 0x1c

    void* Sound(int p_index) const { return m_sounds[p_index]; }
};

#define SOUND(index) reinterpret_cast<CUnkSoundBankShape*>(g_unk0x0065b5f4)->Sound(index)

class CUnkFormSound {
public:
    void Unk0x004d36b0(); // window_button_handlers.cpp
};

class CSndEngine {
public:
    void Unk0x004d2f20(); // sound_engine_destructor.cpp
};

struct CUnkSpokenItem {
    DaviString m_name; // 0x00
    int m_sound;       // 0x04
    int m_kind;        // 0x08

    void Stop()
    {
        switch (m_kind) {
        case 0:
            static_cast<CUnkFormSound*>(SOUND(m_sound))->Unk0x004d36b0();
            break;
        case 1:
            static_cast<CUnkFormSound*>(SOUND(m_sound))->Unk0x004d36b0();
            break;
        case 2:
            static_cast<CUnkFormSound*>(SOUND(m_sound))->Unk0x004d36b0();
            break;
        }
    }
};

class CUnkScriptSpeaker {
public:
    void Unk0x004e83e0();

    int m_unk0x00;
    DaviArray<CUnkSpokenItem*> m_items; // 0x04
    char m_unk0x10[0x1c - 0x10];
    DaviArray<IniEntry*> m_queue; // 0x1c
};

// Does not match yet: the original swaps esi and edi.
// FUNCTION: KNIGHTRIDER 0x004e83e0
void CUnkScriptSpeaker::Unk0x004e83e0()
{
    m_queue.Clear(false);
    int count = m_items.Count();
    for (int i = 0; i < count; i++) {
        if (m_items[i]) {
            m_items[i]->Stop();
            delete m_items[i];
        }
    }
    m_items.Clear(false);
    reinterpret_cast<CSndEngine*>(g_unk0x0065b5f4)->Unk0x004d2f20();
}
