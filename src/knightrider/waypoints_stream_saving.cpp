// Saving the waypoints to a stream. NiDaviWaypointsStreamable is the game's name (from its RTTI); the others are ours.

struct IniUse;
template <class T>
class DaviArray;

// The program shares the constructor of the rows (ini_statistics.cpp); declared whole, so that it stays a call.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

class CUnkOutput {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Write(const void* p_data, unsigned int p_size); // 0x0c
};

class CUnkArchive {
public:
    char m_unk0x00[0x4c];
    CUnkOutput* m_output; // 0x4c
};

class CUnkTextSaver {
public:
    void Unk0x0056c4a0(CUnkArchive* p_archive); // leaf_methods_three.cpp
};

struct CUnkWaypointPlace {
    float m_x, m_y, m_z;
};

class CUnkWaypoint {
public:
    virtual ~CUnkWaypoint();

    int m_id;                  // 0x04
    int m_unk0x08;             // 0x08
    CUnkWaypoint* m_links[4];  // 0x0c
    int m_unk0x1c;             // 0x1c
    int m_unk0x20;             // 0x20
    CUnkWaypointPlace m_place; // 0x24
};

// A link is saved as the number of the waypoint, -1 when there is none.
static inline int LinkNumber(CUnkWaypoint* p_link)
{
    if (p_link) {
        return p_link->m_id;
    }
    return -1;
}

// The row holds waypoints; its declared type only names the shared constructor.
struct CUnkWaypointRow : public DaviArray<IniUse*> {
    CUnkWaypoint* operator[](int p_index) const { return reinterpret_cast<CUnkWaypoint*>(m_items[p_index]); }
    int Count() const { return m_count; }
};

class NiDaviWaypointsStreamable {
public:
    void Unk0x004b2050(CUnkArchive* p_archive);

    // The row, made the first time it is asked for.
    CUnkWaypointRow* Points()
    {
        if (m_points) {
            return m_points;
        }
        m_points = static_cast<CUnkWaypointRow*>(new DaviArray<IniUse*>);
        return m_points;
    }

    char m_unk0x00[0xe0];
    CUnkWaypointRow* m_points; // 0xe0
};

// FUNCTION: KNIGHTRIDER 0x004b2050
void NiDaviWaypointsStreamable::Unk0x004b2050(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextSaver*>(this)->Unk0x0056c4a0(p_archive);
    CUnkWaypointRow* points = Points();
    int count = points->Count();
    p_archive->m_output->Write(&count, 4);
    for (int i = 0; i < points->Count(); i++) {
        int id = (*points)[i]->m_id;
        p_archive->m_output->Write(&id, 4);
        int first = (*points)[i]->m_unk0x1c;
        p_archive->m_output->Write(&first, 4);
        int second = (*points)[i]->m_unk0x20;
        p_archive->m_output->Write(&second, 4);
        int third = (*points)[i]->m_unk0x08;
        p_archive->m_output->Write(&third, 4);
        p_archive->m_output->Write(&(*points)[i]->m_place, sizeof(CUnkWaypointPlace));
        int link0 = LinkNumber((*points)[i]->m_links[0]);
        p_archive->m_output->Write(&link0, 4);
        int link2 = LinkNumber((*points)[i]->m_links[2]);
        p_archive->m_output->Write(&link2, 4);
        int link1 = LinkNumber((*points)[i]->m_links[1]);
        p_archive->m_output->Write(&link1, 4);
        int link3 = LinkNumber((*points)[i]->m_links[3]);
        p_archive->m_output->Write(&link3, 4);
    }
}
