// The constructor of CDaviRaceChunkSystem. The class name is the game's (from its RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_string.h"

struct CUnkMatrix33 {
    float m_entry[3][3];
};

extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: no rotation

// What is drawn and how.
struct CUnkShowFlags {
    CUnkShowFlags()
        : m_on(true), m_unk0x01(true), m_unk0x02(false), m_unk0x03(false), m_sorted(true), m_muted(false), m_placed(true),
          m_unk0x07(true), m_unk0x08(4)
    {
    }

    bool m_on;      // 0x00
    bool m_unk0x01; // 0x01
    bool m_unk0x02; // 0x02
    bool m_unk0x03; // 0x03
    bool m_sorted;  // 0x04
    bool m_muted;   // 0x05
    bool m_placed;  // 0x06
    bool m_unk0x07; // 0x07
    int m_unk0x08;  // 0x08
};

struct CUnkBatchCounts {
    CUnkBatchCounts() : m_states(0), m_batches(0), m_triangles(0) {}

    int m_states;    // 0x00
    int m_batches;   // 0x04
    int m_triangles; // 0x08
};

struct CUnkRow {
    CUnkRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// Found by trying: with these together the original's order comes out.
struct CUnkPartFlags {
    CUnkPartFlags(bool p_inParts) : m_unk0x00(false), m_unk0x01(false), m_unk0x02(false), m_inParts(p_inParts) {}

    bool m_unk0x00;
    bool m_unk0x01;
    bool m_unk0x02;
    bool m_inParts; // 0x03
};

// chunk_system_end.cpp has the destructor, and the types of the members. Of the last rows the numbers are written out here:
// with more constructors inside this one the compiler calls that of the base.
class CDaviRaceChunkSystem : public CDaviRC {
public:
    CDaviRaceChunkSystem(bool p_inParts);
    virtual ~CDaviRaceChunkSystem();

    CUnkRow m_chunks;        // 0x08
    CUnkRow m_rows;          // 0x14
    void* m_first;           // 0x20
    void* m_second;          // 0x24
    int m_unk0x28;           // 0x28
    CUnkShowFlags* m_flags;  // 0x2c
    int m_drawing;           // 0x30: the number of this drawing
    void* m_third;           // 0x34
    CUnkBatchCounts* m_counts; // 0x38
    CUnkRow m_held;          // 0x3c
    CUnkRow m_values;        // 0x48
    void* m_effect;          // 0x54
    CUnkMatrix33 m_turn;     // 0x58
    void* m_textures;        // 0x7c
    CUnkRow m_unk0x80;       // 0x80
    int m_unk0x8c;           // 0x8c
    int m_unk0x90;           // 0x90
    int m_unk0x94;           // 0x94
    int m_unk0x98;           // 0x98
    int m_unk0x9c;           // 0x9c
    int m_unk0xa0;           // 0xa0
    int m_unk0xa4;           // 0xa4
    int m_unk0xa8;           // 0xa8
    int m_unk0xac;           // 0xac
    int m_unk0xb0;           // 0xb0
    CUnkPartFlags m_parts;   // 0xb4
    void* m_whole;           // 0xb8
    DaviString m_path;       // 0xbc
};

// FUNCTION: KNIGHTRIDER 0x004ad780
CDaviRaceChunkSystem::CDaviRaceChunkSystem(bool p_inParts)
    : m_first(0), m_second(0), m_unk0x28(-1), m_flags(0), m_drawing(-1), m_third(0), m_counts(0), m_effect(0),
      m_turn(g_unk0x0065cee0), m_textures(0), m_unk0x8c(0), m_unk0x90(0), m_unk0x94(0), m_unk0x98(0), m_unk0x9c(0),
      m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(50), m_unk0xac(5), m_unk0xb0(30), m_parts(p_inParts), m_whole(0)
{
    m_flags = new CUnkShowFlags;
    m_counts = new CUnkBatchCounts;
}
