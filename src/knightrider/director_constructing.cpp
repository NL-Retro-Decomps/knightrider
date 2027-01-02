// The constructor of the director of a cinematic. CDaviGameObject and CDaviGameObjectCinematicDirector are the
// game's names (from its RTTI); members and the other names are ours.

#include "davi_string.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_unk0x00;
};

struct CUnkDirectorPoint {
    CUnkDirectorPoint() {}
    CUnkDirectorPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005564d0
void Unk0x005564d0()
{
}
#pragma auto_inline(on)

struct CUnkPlainRow {
    CUnkPlainRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The states, sorted by name: CUnkStatesByName of director_state_adding.cpp, which searches it (0x00420450).
struct CUnkSortedRow : public CUnkPlainRow {
    CUnkSortedRow(void (*p_compare)()) : m_descending(0), m_compare(p_compare), m_unique(true) {}

    int m_descending;    // 0x0c
    void (*m_compare)(); // 0x10
    bool m_unique;       // 0x14
};

class CDaviGameObjectCinematicDirector : public CDaviGameObject {
public:
    CDaviGameObjectCinematicDirector(const DaviString& p_name, void* p_maker);
    virtual ~CDaviGameObjectCinematicDirector();

    CUnkSortedRow m_byName; // 0xc4
    int m_first;            // 0xdc
    int m_current;          // 0xe0
    CUnk0x004cbf90 m_unk0xe4;
    CUnkDirectorPoint m_unk0xe8;
};

// FUNCTION: KNIGHTRIDER 0x004200d0
CDaviGameObjectCinematicDirector::CDaviGameObjectCinematicDirector(const DaviString& p_name, void* p_maker)
    : CDaviGameObject((void*) &p_name, p_maker), m_byName(Unk0x005564d0), m_first(-1), m_current(-1),
      m_unk0xe4(0)
{
    m_unk0xe8 = CUnkDirectorPoint(0.0f, 0.0f, 0.0f);
}
