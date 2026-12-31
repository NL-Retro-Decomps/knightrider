// Functions that only call the run-time library. The names are ours.

#include <stdio.h>
#include <string.h>

// FUNCTION: KNIGHTRIDER 0x00482060
size_t Unk0x00482060(void* p_buffer, size_t p_size, size_t p_count, FILE* p_file)
{
    return fread(p_buffer, p_size, p_count, p_file);
}

// FUNCTION: KNIGHTRIDER 0x00482040
size_t Unk0x00482040(const void* p_buffer, size_t p_size, size_t p_count, FILE* p_file)
{
    return fwrite(p_buffer, p_size, p_count, p_file);
}

// FUNCTION: KNIGHTRIDER 0x00482090
int Unk0x00482090(FILE* p_file, long p_offset, int p_origin)
{
    return fseek(p_file, p_offset, p_origin);
}

// FUNCTION: KNIGHTRIDER 0x004820b0
long Unk0x004820b0(FILE* p_file)
{
    return ftell(p_file);
}

// The table of open files; see save_file_sizes.cpp.
struct CUnkTableSlot {
    int m_kind;   // 0x00
    int m_id;     // 0x04
    int m_first;  // 0x08
    int m_second; // 0x0c
};

extern CUnkTableSlot g_unk0x0065a530[32];

// FUNCTION: KNIGHTRIDER 0x00480df0
void Unk0x00480df0()
{
    CUnkTableSlot* slot = g_unk0x0065a530;
    int left = 32;
    do {
        slot->m_id = -1;
        slot->m_first = 0;
        slot->m_second = 0;
        slot++;
    } while (--left);
}

class CUnkMessageHolder {
public:
    void Unk0x00481e30(const char* p_text);

    char m_unk0x00[0xc];
    char m_message[0x100]; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00481e30
void CUnkMessageHolder::Unk0x00481e30(const char* p_text)
{
    strncpy(m_message, p_text, 0x100);
}

class CUnkOwnedText {
public:
    void Unk0x004817d0(const char* p_text);

    char* m_text;
};

// FUNCTION: KNIGHTRIDER 0x004817d0
void CUnkOwnedText::Unk0x004817d0(const char* p_text)
{
    m_text = new char[strlen(p_text) + 1];
    strcpy(m_text, p_text);
}

struct CUnkNamedSlot {
    char* m_name;
    int m_unk0x04[2];
};

class CUnkNamedSlots {
public:
    bool Unk0x00481920(const char* p_name);

    int m_unk0x00;
    CUnkNamedSlot* m_slots; // 0x04
    int m_count;            // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00481920
bool CUnkNamedSlots::Unk0x00481920(const char* p_name)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (_strcmpi(m_slots[i].m_name, p_name) == 0) {
            return true;
        }
    }
    return false;
}
