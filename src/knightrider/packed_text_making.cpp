// Keeping a text compressed: the packer, and the packed text that uses it. packed_text.cpp reads the text back.
// CDaviCodec and CDaviLzssCodec are the game's names (from its RTTI), the others are ours.

#include <stdio.h>
#include <string.h>

class CDaviCodec {
public:
    CDaviCodec();
    virtual ~CDaviCodec();
};

// Its virtual table (0x00613c2c) has the packer right behind the destructor, and the unpacker (0x004e1d40) after that. The
// packer is not declared virtual here, as the unpacker is not in packed_text.cpp; the two calls are direct ones.
// packed_text.cpp and deleting_destructors4.cpp call the members m_unk0x04 and m_unk0x08. The names here rest on what
// 0x004e1b00 does with them.
class CDaviLzssCodec : public CDaviCodec {
public:
    CDaviLzssCodec(); // deleting_destructors4.cpp: a window of 0x400, and no reports
    virtual ~CDaviLzssCodec();
    int Unk0x004e1b00(char* p_to, const char* p_from, int p_size);

    int m_window;   // 0x04: how far back the packer looks, and the longest run that it counts
    bool m_reports; // 0x08: whether it prints how far it is
};

// The same object, as packing_matches.cpp has it.
class CUnkPacker {
public:
    int Unk0x004e1920(const char* p_data, int p_size, int p_position, int* p_length); // the same bytes, earlier
    int Unk0x004e1a20(const char* p_data, int p_size, int p_position, int* p_length); // the same bytes backwards
};

// printf: STRONGLY SUPPORTED, from the texts with "%d%%\r" and "%0.2f%%\r" that 0x004e1b00 gives it with one value. The
// code there cannot be read in the file, so it is not compared.
// LIBRARY: KNIGHTRIDER 0x0055885b
// _printf

// What a group of packed bytes begins with. Other bytes stand for themselves.
enum {
    c_backwardsFar = 0xf8,  // distance (2 bytes) and length: bytes from before, read backwards
    c_backwardsNear = 0xf9, // the same, distance of 1 byte
    c_three = 0xfa,         // one byte, three times
    c_earlierNear = 0xfb,   // distance (1 byte) and length: bytes from before
    c_earlierFar = 0xfc,    // the same, distance of 2 bytes
    c_runLong = 0xfd,       // a byte and how often it comes (2 bytes)
    c_runShort = 0xfe,      // the same, 1 byte
    c_plain = 0xff          // a byte that is one of these itself
};

// Packs a text and gives the packed size, or -1 as soon as that is not smaller than the text.
// Does not match yet: the two lengths and this have each other's place on the stack (in the original the lengths are
// neighbours, at esp+0x14 and esp+0x18, above this), and our compiler reads backwardsLength already before the loop over
// the run, where the original reads it only where it is used. Both lengths in one array or struct did not help: that moves them
// above all other locals.
// That each branch moves the position itself was found by trying.
// FUNCTION: KNIGHTRIDER 0x004e1b00
int CDaviLzssCodec::Unk0x004e1b00(char* p_to, const char* p_from, int p_size)
{
    int at = 0;
    int shown = 0;
    int packed = 0;
    int earlierLength;
    int backwardsLength;
    while (at < p_size) {
        int earlier = reinterpret_cast<CUnkPacker*>(this)->Unk0x004e1920(p_from, p_size, at, &earlierLength);
        int backwards = reinterpret_cast<CUnkPacker*>(this)->Unk0x004e1a20(p_from, p_size, at, &backwardsLength);
        unsigned char first = p_from[at];
        int run = 0;
        while (run < m_window && run + at < p_size && static_cast<unsigned char>(p_from[at + run]) == first) {
            run++;
        }
        if (run > 2 && run > earlierLength && run > backwardsLength) {
            if (run <= 0xff) {
                if (run == 3) {
                    p_to[packed++] = static_cast<char>(c_three);
                    p_to[packed++] = p_from[at];
                }
                else {
                    p_to[packed++] = static_cast<char>(c_runShort);
                    p_to[packed++] = p_from[at];
                    p_to[packed++] = run;
                }
                at += run;
            }
            else {
                p_to[packed++] = static_cast<char>(c_runLong);
                p_to[packed++] = p_from[at];
                p_to[packed++] = run;
                p_to[packed++] = run >> 8;
                at += run;
            }
        }
        else if (earlier != -1 && backwardsLength < earlierLength) {
            if (earlier <= 0xff) {
                p_to[packed++] = static_cast<char>(c_earlierNear);
                p_to[packed++] = earlier;
                p_to[packed++] = earlierLength;
                at += earlierLength;
            }
            else {
                p_to[packed++] = static_cast<char>(c_earlierFar);
                p_to[packed++] = earlier;
                p_to[packed++] = earlier >> 8;
                p_to[packed++] = earlierLength;
                at += earlierLength;
            }
        }
        else if (backwards != -1) {
            if (backwards <= 0xff) {
                p_to[packed++] = static_cast<char>(c_backwardsNear);
                p_to[packed++] = backwards;
                p_to[packed++] = backwardsLength;
                at += backwardsLength;
            }
            else {
                p_to[packed++] = static_cast<char>(c_backwardsFar);
                p_to[packed++] = backwards;
                p_to[packed++] = backwards >> 8;
                p_to[packed++] = backwardsLength;
                at += backwardsLength;
            }
        }
        else {
            if (first < c_backwardsFar) {
                p_to[packed++] = first;
            }
            else {
                p_to[packed++] = static_cast<char>(c_plain);
                p_to[packed++] = p_from[at];
            }
            at++;
        }
        int percent = at * 100 / p_size;
        if (shown != percent) {
            if (m_reports) {
                printf("Compressing: %d%%\r", percent);
            }
            shown = percent;
        }
        if (packed >= p_size) {
            return -1;
        }
    }
    if (m_reports) {
        printf("Compressed size: %0.2f%%\r", packed * 100.0f / p_size);
    }
    return packed;
}

void* DefaultAllocate(int p_size); // default_allocator_calls.cpp
void DefaultFree(void* p_block);

// How many bytes the blocks for texts took in all, and how many were given back.
extern int g_unk0x0065bbdc; // packed_text.cpp
extern int g_unk0x0065bbe0; // menu_sound_settings.cpp

// How many bytes all texts took as they are kept, and how many they have themselves.
// GLOBAL: KNIGHTRIDER 0x0065bbe4
int g_unk0x0065bbe4;
// GLOBAL: KNIGHTRIDER 0x0065bbe8
int g_unk0x0065bbe8;

// A block for a text, with a 'U' behind its end.
inline char* NewBlock(int p_size)
{
    g_unk0x0065bbdc += p_size;
    char* block = static_cast<char*>(DefaultAllocate(p_size + 1));
    block[p_size] = 'U';
    return block;
}

inline void FreeBlock(char* p_block, int p_size)
{
    g_unk0x0065bbe0 += p_size;
    DefaultFree(p_block);
}

// As packed_text.cpp has it.
class PackedText {
public:
    void Unk0x004e1650(const char* p_text, unsigned int p_size);

private:
    char* m_block; // 0x00
    int m_packed;  // 0x04
    int m_size;    // 0x08
    bool m_owns;   // 0x0c
};

// Takes a text: packed when it is longer than 32 bytes and that makes it smaller, and as it is otherwise.
// FUNCTION: KNIGHTRIDER 0x004e1650
void PackedText::Unk0x004e1650(const char* p_text, unsigned int p_size)
{
    m_block = 0;
    m_packed = p_size;
    m_size = p_size;
    m_owns = true;
    char* packed = 0;
    int room = -1;
    if (m_size > 32) {
        CDaviLzssCodec codec;
        room = m_size * 2 + 100;
        packed = NewBlock(room);
        int length = codec.Unk0x004e1b00(packed, p_text, m_size);
        if (length > 0 && length < static_cast<int>(p_size)) {
            m_packed = length;
        }
        else {
            FreeBlock(packed, room);
            packed = 0;
        }
    }
    m_block = NewBlock(m_packed);
    if (packed) {
        memcpy(m_block, packed, m_packed);
        FreeBlock(packed, room);
    }
    else {
        memcpy(m_block, p_text, m_packed);
    }
    g_unk0x0065bbe4 += m_packed;
    g_unk0x0065bbe8 += m_size;
}
