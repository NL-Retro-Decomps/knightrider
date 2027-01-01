// Loading the waypoints; waypoints_stream_saving.cpp saves them. NiDaviWaypointsStreamable is the game's name (from
// its RTTI); members and the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkSource {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(void* p_to, int p_size); // 0x08
};

class CUnkArchive {
public:
    char m_unk0x00[0x48];
    CUnkSource* m_input; // 0x48
};

struct CUnkTwelve {
    int m_a[3];
};

void Unk0x004b3ff0(CUnkSource* p_source, CUnkTwelve* p_to, int p_count);
void Unk0x004b40d0(CUnkSource* p_source, int* p_to, int p_count);

class CUnkTextLoader {
public:
    void Unk0x0056c1c0(CUnkArchive* p_archive);
};

// A point with shadows of its own (shadowed_point.cpp); it is made by the call that small_defaults.cpp names.
class CUnkShadowedPoint {
public:
    virtual ~CUnkShadowedPoint();
};

class CUnkObject0x004ab4e0 : public CUnkShadowedPoint {
public:
    CUnkObject0x004ab4e0();

    int m_index;                  // 0x04
    int m_unk0x08;                // 0x08
    CUnkObject0x004ab4e0* m_unk0x0c;
    CUnkObject0x004ab4e0* m_unk0x10;
    CUnkObject0x004ab4e0* m_unk0x14;
    CUnkObject0x004ab4e0* m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    CUnkTwelve m_place;           // 0x24
    char m_unk0x30[0x1c];
};

struct IniEntry;
class CDaviIniFile;

// The program folded these members of rows of pointers into one each, under these names.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item);
};

template <>
class DaviArray<IniEntry*> {
public:
    void Clear(bool p_free);
};

struct IniUse;

// The rows of a kind are made empty by one function of their own (ini_statistics.cpp).
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
};

// The row of waypoints.
class CUnkWaypointRow : public DaviArray<IniUse*> {
public:
    CUnkObject0x004ab4e0** m_items; // 0x00
    int m_count;                    // 0x04
    int m_capacity;                 // 0x08
};

class NiDaviWaypointsStreamable {
public:
    void Unk0x004b21e0(CUnkArchive* p_archive);

    CUnkWaypointRow* Row()
    {
        if (!m_row) {
            m_row = new CUnkWaypointRow;
        }
        return m_row;
    }

    // The waypoint with this number, made when the row does not reach it yet.
    CUnkObject0x004ab4e0* At(int p_index)
    {
        CUnkWaypointRow* row = Row();
        while (row->m_count - 1 < p_index) {
            reinterpret_cast<DaviArray<CDaviIniFile*>*>(row)->Add(
                reinterpret_cast<CDaviIniFile*>(new CUnkObject0x004ab4e0)
            );
        }
        return row->m_items[p_index];
    }

    char m_unk0x00[0xe0];
    CUnkWaypointRow* m_row; // 0xe0
};


// Does not match yet: the original keeps other values in registers.
// FUNCTION: KNIGHTRIDER 0x004b21e0
void NiDaviWaypointsStreamable::Unk0x004b21e0(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextLoader*>(this)->Unk0x0056c1c0(p_archive);
    if (m_row) {
        for (int i = 0; i < m_row->m_count; i++) {
            delete m_row->m_items[i];
        }
    }
    if (m_row) {
        reinterpret_cast<DaviArray<IniEntry*>*>(m_row)->Clear(true);
        operator delete(m_row);
    }
    int count;
    Unk0x004b40d0(p_archive->m_input, &count, 1);
    for (int i = 0; i < count; i++) {
        int index;
        Unk0x004b40d0(p_archive->m_input, &index, 1);
        CUnkObject0x004ab4e0 unused;
        CUnkObject0x004ab4e0* point = index == -1 ? &unused : At(index);
        point->m_index = index;
        Unk0x004b40d0(p_archive->m_input, &point->m_unk0x1c, 1);
        Unk0x004b40d0(p_archive->m_input, &point->m_unk0x20, 1);
        Unk0x004b40d0(p_archive->m_input, &point->m_unk0x08, 1);
        Unk0x004b3ff0(p_archive->m_input, &point->m_place, 1);
        int link0c;
        int link14;
        int link10;
        int link18;
        p_archive->m_input->Read(&link0c, 4);
        p_archive->m_input->Read(&link14, 4);
        p_archive->m_input->Read(&link10, 4);
        p_archive->m_input->Read(&link18, 4);
        if (link0c != -1) {
            point->m_unk0x0c = At(link0c);
        }
        if (link14 != -1) {
            point->m_unk0x14 = At(link14);
        }
        if (link10 != -1) {
            point->m_unk0x10 = At(link10);
        }
        if (link18 != -1) {
            point->m_unk0x18 = At(link18);
        }
    }
}
