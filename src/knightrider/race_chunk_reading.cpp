// Reading the list of chunks from a stream; chunk_list_stream_saving.cpp saves it. NiDaviChunkListStreamable and
// CChunkColorList are the game's names (from its RTTI), the others are ours.
//
// The name has to sort after member_constructors2.cpp: this file makes a table and a deleting destructor of
// CChunkColorList too (0x00612a14, 0x004aa530), and the linker takes the first ones it meets.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkSource {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(void* p_to, int p_size); // vtable+0x08
};

class CUnkArchive {
public:
    char m_unk0x00[0x48];
    CUnkSource* m_input; // 0x48
};

void Unk0x004b40f0(CUnkSource* p_source, short* p_to, int p_count); // tiny_calls2.cpp: reads short numbers
void Unk0x004b4110(CUnkSource* p_source, char* p_to, int p_count);  // tiny_calls2.cpp: reads bytes

class CUnkTextLoader {
public:
    void Unk0x0056c1c0(CUnkArchive* p_archive); // leaf_methods_three.cpp
};

struct CUnkShortPoint {
    CUnkShortPoint() : m_x(0), m_y(0), m_z(0) {}

    short m_x, m_y, m_z;
};

struct CUnkByteColour {
    CUnkByteColour() : m_r(0), m_g(0), m_b(0) {}

    char m_r, m_g, m_b;
};

// One entry of the list of colours: leaf_methods_three.cpp and small_tables.cpp have the functions of its row.
struct CUnkTenBytes {
    CUnkTenBytes() : m_unk0x09(0) {}

    CUnkShortPoint m_place;  // 0x00
    CUnkByteColour m_colour; // 0x06
    char m_unk0x09;          // 0x09
};

static inline void Read(CUnkArchive* p_archive, CUnkShortPoint& p_place)
{
    short read[3];
    Unk0x004b40f0(p_archive->m_input, read, 3);
    p_place.m_x = read[0];
    p_place.m_y = read[1];
    p_place.m_z = read[2];
}

static inline void Read(CUnkArchive* p_archive, CUnkByteColour& p_colour)
{
    char read[3];
    Unk0x004b4110(p_archive->m_input, read, 3);
    p_colour.m_r = read[0];
    p_colour.m_g = read[1];
    p_colour.m_b = read[2];
}

struct CUnkBlock10;
CUnkBlock10* Unk0x004b41f0(const CUnkBlock10* p_first, const CUnkBlock10* p_last, CUnkBlock10* p_to);

// Declared whole, so that the function stays a call.
template <>
class DaviArray<CUnkTenBytes> {
public:
    void Reserve(int p_capacity); // 0x004b3f70
};

// The constructor that the linker kept for these rows (ini_statistics.cpp).
struct IniUse;
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
};

class CUnkColourRow : public DaviArray<IniUse*> {
public:
    ~CUnkColourRow()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    // Moves the row to new memory.
    __forceinline void Move(int p_capacity)
    {
        CUnkTenBytes* items = (CUnkTenBytes*) operator new(p_capacity * sizeof(CUnkTenBytes));
        Unk0x004b41f0(reinterpret_cast<CUnkBlock10*>(m_items), reinterpret_cast<CUnkBlock10*>(m_items + m_count),
            reinterpret_cast<CUnkBlock10*>(items));
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    __forceinline void Add(const CUnkTenBytes& p_item)
    {
        if (m_count + 1 > m_capacity) {
            // Written out, because NextCapacity of davi_array.h takes the larger number in an `if`; the original has the
            // form of `?:` (0x004b19fd, docs/COMPILER.md on 0x48fdc0).
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0xccccccc) {
                capacity = 0xccccccc;
            }
            reinterpret_cast<DaviArray<CUnkTenBytes>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkTenBytes(p_item);
        m_count++;
    }

    CUnkTenBytes* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CChunkColorList : public CDaviRC {
public:
    CChunkColorList() {}

    CUnkColourRow m_colours; // 0x08
};

struct CUnkPlace3 {
    float m_x;
    float m_y;
    float m_z;
};
struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};
extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, of small_vectors.cpp

// What the file knows of one chunk.
struct CUnkChunkRecord {
    CUnkChunkRecord(int p_index) : m_index(p_index), m_point(g_unk0x0065ce60), m_unk0x10(-1) {}

    void Unk0x004b1850(CUnkArchive* p_archive, int p_version);

    int m_index;                           // 0x00
    CUnkTriple3 m_point;                   // 0x04
    int m_unk0x10;                         // 0x10
    CDaviRCPtr<CChunkColorList> m_colours; // 0x14
};

// Reads a chunk of a file of this version: the list of colours came with version -2, its last byte with version -4.
// FUNCTION: KNIGHTRIDER 0x004b1850
void CUnkChunkRecord::Unk0x004b1850(CUnkArchive* p_archive, int p_version)
{
    p_archive->m_input->Read(&m_point, sizeof(m_point));
    if (p_version <= -2) {
        int count;
        p_archive->m_input->Read(&count, sizeof(count));
        if (count > 0) {
            if (!m_colours.Get()) {
                m_colours = new CChunkColorList;
            }
            // The original tests it a second time (0x004b18fd).
            if (count > 0) {
                CUnkColourRow& row = m_colours->m_colours;
                if (count > row.m_capacity) {
                    row.Move(count);
                }
                for (int i = 0; i < count; i++) {
                    CUnkTenBytes colour;
                    Read(p_archive, colour.m_place);
                    Read(p_archive, colour.m_colour);
                    if (p_version <= -4) {
                        p_archive->m_input->Read(&colour.m_unk0x09, 1);
                    }
                    m_colours->m_colours.Add(colour);
                }
            }
        }
    }
}

// The same record under the names of the functions that the linker kept for it.
struct CUnkTaggedPlace {
    CUnkTaggedPlace(const CUnkTaggedPlace& p_other); // 0x004b1ef0

    int m_unk0x00[6];
};
CUnkTaggedPlace* Unk0x004b4230(CUnkTaggedPlace* p_from, CUnkTaggedPlace* p_end, CUnkTaggedPlace* p_to);

struct CUnkNamedPointer {
    char m_unk0x00[0x14];
    CDaviRCPtr<CDaviRC> m_object; // 0x14
};

// The number of steps was found by trying: with these the compiler calls the deleting destructor of a record as the
// original does. With one step and inline_depth(3) the function does not match.
static inline void EndRecord(CUnkNamedPointer* p_record) { p_record->~CUnkNamedPointer(); }
static inline void EndRecord2(CUnkNamedPointer* p_record) { EndRecord(p_record); }
static inline void EndRecord3(CUnkNamedPointer* p_record) { EndRecord2(p_record); }
static inline void EndRecord4(CUnkNamedPointer* p_record) { EndRecord3(p_record); }
static inline void EndRecord5(CUnkNamedPointer* p_record) { EndRecord4(p_record); }
static inline void EndRecord6(CUnkNamedPointer* p_record) { EndRecord5(p_record); }
static inline void EndRecordDeep(CUnkNamedPointer* p_record) { EndRecord6(p_record); }

class CUnkRecordRow {
public:
    void Clear()
    {
        CUnkChunkRecord* end = m_items + m_count;
        for (CUnkChunkRecord* item = m_items; item != end; item++) {
            EndRecordDeep(reinterpret_cast<CUnkNamedPointer*>(item));
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    __forceinline void Move(int p_capacity)
    {
        CUnkChunkRecord* items = (CUnkChunkRecord*) operator new(p_capacity * sizeof(CUnkChunkRecord));
        CUnkChunkRecord* to = items;
        CUnkChunkRecord* end = m_items + m_count;
        for (CUnkChunkRecord* from = m_items; from != end; from++) {
            new (to) CUnkTaggedPlace(reinterpret_cast<const CUnkTaggedPlace&>(*from));
            EndRecordDeep(reinterpret_cast<CUnkNamedPointer*>(from));
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    __forceinline void Add(const CUnkChunkRecord& p_item)
    {
        if (m_count + 1 > m_capacity) {
            // Written out, because NextCapacity of davi_array.h takes the larger number in an `if`; the original has the
            // form of `?:` (0x004b1e15, docs/COMPILER.md on 0x48fdc0).
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x5555555) {
                capacity = 0x5555555;
            }
            CUnkChunkRecord* items = (CUnkChunkRecord*) operator new(capacity * sizeof(CUnkChunkRecord));
            Unk0x004b4230(reinterpret_cast<CUnkTaggedPlace*>(m_items),
                reinterpret_cast<CUnkTaggedPlace*>(m_items + m_count), reinterpret_cast<CUnkTaggedPlace*>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkTaggedPlace(reinterpret_cast<const CUnkTaggedPlace&>(p_item));
        m_count++;
    }

    CUnkChunkRecord* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class NiDaviChunkListStreamable {
public:
    void Unk0x004b1c90(CUnkArchive* p_archive);

    char m_unk0x00[0xe0];
    CUnkRecordRow m_records; // 0xe0
    int m_version;           // 0xec
};

// The first number is the version when it is negative; in older files it is the number of chunks.
// FUNCTION: KNIGHTRIDER 0x004b1c90
void NiDaviChunkListStreamable::Unk0x004b1c90(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextLoader*>(this)->Unk0x0056c1c0(p_archive);
    m_records.Clear();
    int count;
    // The block ends the life of the version: the original uses its place on the stack again for the number of the loop
    // (0x004b1cf6, 0x004b1db6). Without the block the function does not match.
    {
        int version = -1;
        p_archive->m_input->Read(&version, sizeof(version));
        if (version >= 0) {
            count = version;
            m_version = -1;
        }
        else {
            m_version = version;
            p_archive->m_input->Read(&count, sizeof(count));
        }
    }
    if (count > m_records.m_capacity) {
        m_records.Move(count);
    }
    for (int i = 0; i < count; i++) {
        CUnkChunkRecord record(i);
        record.Unk0x004b1850(p_archive, m_version);
        m_records.Add(record);
    }
}
