// Reading a text back that is kept compressed. CDaviCodec and CDaviLzssCodec are the game's names (from its RTTI),
// the others are ours.

#include "davi_string.h"

#include <string.h>

class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec(); // deleting_destructors4.cpp
    virtual ~CDaviLzssCodec();
    int Unk0x004e1d40(char* p_to, const char* p_from, int p_size);

    int m_unk0x04;
    bool m_unk0x08;
};

void* DefaultAllocate(int p_size);
void DefaultFree(void* p_block);

extern int g_unk0x0065bbe0; // menu_sound_settings.cpp

// GLOBAL: KNIGHTRIDER 0x0065bbdc
int g_unk0x0065bbdc;

// As ini_raw_text.h has it.
class PackedText {
public:
    void Unpack(DaviString& p_text) const;

private:
    const char* m_block; // 0x00
    int m_packed;        // 0x04
    int m_size;          // 0x08
    bool m_owns;         // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004e17d0
void PackedText::Unpack(DaviString& p_text) const
{
    int size = m_size;
    if (m_packed != size) {
        g_unk0x0065bbdc += size;
        char* text = static_cast<char*>(DefaultAllocate(size + 1));
        text[size] = 'U';
        if (m_packed == m_size) {
            memcpy(text, m_block, m_packed);
        }
        else {
            CDaviLzssCodec codec;
            codec.Unk0x004e1d40(text, m_block, m_packed);
        }
        p_text = DaviString(text, 0, size - 1);
        g_unk0x0065bbe0 += size;
        DefaultFree(text);
    }
    else {
        p_text = DaviString(m_block, 0, size - 1);
    }
}
